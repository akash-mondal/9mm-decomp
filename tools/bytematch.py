"""bytematch.py OUT: progress report for bytematch.dev in objdiff's report format.
"Matched" = our C++ compiled with clang 18 (-O1, -O2 or -Os) gives exactly the bytes of the original function, with calls compared by their target.
The original was built with GCC 4.2, so few functions match that way. What passed the behaviour test goes to functional.json instead:
high = every branch ran and matched, medium = some branches were not reached, low = written but not run by the test."""
import sys,os,re,json,sqlite3,struct,collections
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import nine as g; t9=g.t9; todo=g.todo
import capstone
GI='/dev/shm/9mm/guard/src/include'
if os.path.exists(GI+'/all.h'): g.INC[1]=GI
def orig(a,n):
    I=t9.info(); return I['real'][a-I['base']:a-I['base']+n] if 'base' in I else image(a,n)
_I=[]
def image(a,n):
    """bytes of the program at an address, from the file's segments"""
    if not _I:
        d=open(t9.R+'/game/9mm','rb').read(); o=28; b=0
        if d[:4]==b'\xca\xfe\xba\xbe':
            for i in range(struct.unpack_from('>I',d,4)[0]):
                c,_,of,sz,_=struct.unpack_from('>5I',d,8+20*i)
                if c==7: d=d[of:of+sz]
        for _ in range(struct.unpack_from('<I',d,16)[0]):
            c,s=struct.unpack_from('<2I',d,o)
            if c==1: va,vs,fo,fs=struct.unpack_from('<4I',d,o+24); _I.append((va,d[fo:fo+fs]))
            o+=s
    for va,b in _I:
        if va<=a<va+len(b): return b[a-va:a-va+n]
    return b''
def norm(code,at):
    """instructions, with near calls and jumps as their targets; None if something cannot be read"""
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); o=[]; n=0
    for i in md.disasm(code,at):
        b=bytes(i.bytes); n+=len(b)
        if b[0] in(0xe8,0xe9) and len(b)==5: t=(i.address+5+struct.unpack('<i',b[1:])[0])&0xffffffff; o.append((b[:1],t-at if at<=t<at+len(code) else t))
        else: o.append((b,0))
    return o if n==len(code) else None
def one(f):
    I=t9.info(); d=None; R=[]
    try:
        A=[r[0] for r in sqlite3.connect(f'file:{g.R}/work.db?mode=ro',uri=True).execute("select addr from fn where file=? and state in('pass','partial','untested')",(f,))]
        d,_=t9.objs(str(g.SRC/f),g.INC,('-O1','-O2','-Os'))
        for a in A:
            z=I['NEXT'][a]-a; w=image(a,z); k=len(w)
            while k>1 and w[k-1] in(0x90,0) and w[k-2] in(0x90,0,0xc3): k-=1       # padding up to the next function
            if k>1 and w[k-1] in(0x90,0) and w[k-2]==0xc3: k-=1
            W=norm(w[:k],a); ok=False
            for op in('-O1','-O2','-Os'):
                for n in I['F'][a]:
                    try: bl=t9.link(f'{d}/{op}.o',n)
                    except Exception: continue
                    e=struct.unpack_from('<I',bl)[0]; c=bl[16+e-0x10000000:][:k]
                    X=norm(c,e)
                    if W and X==W: ok=True
                    break
                if ok: break
            R.append((a,ok))
    except (Exception,SystemExit): pass
    finally:
        if d: t9.drop(d)
    return R
def measures(F,units=1):
    c=sum(x['size'] for x in F); m=sum(x['size'] for x in F if x['fuzzy_match_percent']==100); k=sum(x['fuzzy_match_percent']==100 for x in F); p=lambda a,b:100*a/b if b else 0
    return dict(fuzzy_match_percent=p(m,c),total_code=str(c),matched_code=str(m),matched_code_percent=p(m,c),total_data='0',matched_data='0',matched_data_percent=0,total_functions=len(F),matched_functions=k,matched_functions_percent=p(k,len(F)),complete_code='0',complete_code_percent=0,complete_data='0',complete_data_percent=0,total_units=units,complete_units=0)
CAT={'game':'Game code','engine':'Engine and middleware','templates':'Templates and inline code','library':'Libraries and compiler-made code'}
def main(out):
    I=t9.info(); d=g.W(); rows={r['addr']:r for r in d.execute('select addr,cls,state,file from fn')}; done={a:r for a,r in rows.items() if r['state'] in('pass','partial','untested')}
    with Pool(8) as p: M={a for R in p.imap_unordered(one,sorted({r['file'] for r in done.values()})) for a,ok in R if ok}
    U=collections.defaultdict(list); K={}; P={}; fun=[]
    for a in I['A']:
        r=rows.get(a); c=todo.cls(a); cl=re.sub(r'[^\w:]','_',r['cls'] if r and r['cls'] else '') if r else ''
        lib=bool(r) and cl.split('::')[0] in('glitch','gameswf','vox','slim','boost','tinyxml','iaabbox','irr')
        k='engine' if lib else 'game' if r else 'templates' if c=='template/inline' else 'library'
        u=(done[a]['file'][:-4] if a in done else cl.replace('::','/') or 'free_functions') if r else c.replace('/','_or_').replace(' ','_')
        u=k+'/'+u; K[u]=k
        if a in done: P[u]='src/'+done[a]['file']; fun.append({'name':I['F'][a][0],'confidence':{'pass':'high','partial':'medium'}.get(done[a]['state'],'low')})
        z=I['NEXT'][a]-a; U[u].append({'name':I['F'][a][0],'size':z,'fuzzy_match_percent':100 if a in M else 0,'metadata':{'demangled_name':g.dem(a)[:300],'virtual_address':str(a)},'address':str(a)})
    units=[]
    for u in sorted(U):
        F=[dict(x,size=str(x['size'])) for x in U[u]]; m={'complete':False,'progress_categories':[K[u]]}
        if u in P: m['source_path']=P[u]
        units.append({'name':u,'measures':measures(U[u]),'sections':[],'functions':F,'metadata':m})
    cats=[{'id':k,'name':n,'measures':measures([x for u in U if K[u]==k for x in U[u]],sum(K[u]==k for u in U))} for k,n in CAT.items()]
    os.makedirs(out,exist_ok=True); rep={'measures':measures([x for F in U.values() for x in F],len(U)),'units':units,'version':2,'categories':cats}
    json.dump(rep,open(out+'/report.json','w'),separators=(',',':')); fun=[x for x,a in zip(fun,[a for a in I['A'] if a in done]) if a not in M]
    json.dump({'functions':fun},open(out+'/functional.json','w'),indent=0); print(rep['measures']); print(len(M),'byte for byte;',collections.Counter(x['confidence'] for x in fun)); [print(c['name'],c['measures']['total_functions'],c['measures']['total_code']) for c in cats]
if __name__=='__main__': main(sys.argv[1])
