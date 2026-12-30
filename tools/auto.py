"""auto.py: writes functions without a model. For every function that is not identical yet and that nobody works on: draft -> C++ (gen.py)
-> compile, repair by the compiler's messages, compare (fast.py). What is byte for byte identical goes into the file of its class,
is checked there again with the ordinary comparer (m9.py), stored and committed.
  auto.py round [MAXSIZE] [N]     one round over everything; prints what was won
Results of tries that failed stay in /dev/shm/9mm/auto.pkl (best text and score), food for perm.py"""
import sys,os,re,json,time,pickle,collections,fcntl,subprocess,random
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import typed,gen,fast,m9,t9,nine as g
os.environ['ROUND']='1' # typed.get: the headers of the start of the round stay
P='/dev/shm/9mm/auto.pkl'; F=None; S=str(g.SRC)
def fresh():
    global F
    if F is None or F.d!=os.path.realpath(fast.O+'/now'):
        if F: F.close()
        F=fast.Fast()
    return F
def tryout(a,C,A):
    """-> (identical, score, diffs or error, text, address of the key function)"""
    F=fresh(); b=None
    for t in C:
        r=F.score(t,A); n=0
        while isinstance(r,str) and n<5:
            t2=gen.repair(t,r); n+=1
            if not t2 or t2==t: break
            t=t2; r=F.score(t,A)
        key=None
        if not isinstance(r,str) and not r[a][0] and 'dword ptr [0x1000' in str(r[a][2]):
            z=gen.keystub(a)
            if z:
                r2=F.score(t+z[0],A)
                if not isinstance(r2,str) and r2[a][1]>r[a][1]: r=r2; key=z[1]
        x=(False,-1.0,r,t,key,[]) if isinstance(r,str) else (r[a][0],r[a][1],r[a][2] if not r[a][0] else '',t,key,[y for y in A if r[y][0]])
        if b is None or x[:2]>b[:2]: b=x
        if x[0]: break
    return b
def job(L):
    try: T=typed.get(L)
    except Exception: T={}
    o=[]
    for a in L:
        b=None
        try:
            C,why=gen.cands(a,T[a]) if a in T else ([], 'no draft')
            b=tryout(a,C,gen.sibs(a)) if C else None
        except Exception as z: why='bug '+type(z).__name__+' '+str(z)[:80]
        o.append((a,b,why,T.get(a)))
    return o
INCS={}
def includes(t,cls):
    H=gen.files(); o=[]
    if cls in H: o.append(H[cls])
    for w in sorted(set(re.findall(r'\b(?:\w+::)*\w+',t))):
        p=w.split('::')
        for n in(len(p),len(p)-1):
            c='::'.join(p[:n])
            if c in H and H[c] not in o: o.append(H[c]); break
    return o
def assemble(old,items,full):
    """text of a file with new definitions: falling addresses, prototypes in front"""
    pro=[]; D=[]
    for a,t in sorted(items.items(),reverse=True):
        h=[]; L=t.split('\n')
        while L and (L[0].startswith('extern "C"') and L[0].endswith(';') or re.match(r'(namespace \w+ \{ )*(static )?[^{]*\);( \})*$',L[0]) and '{' not in L[1:2] or not L[0].strip()):
            if L[0].strip(): h.append(L[0])
            L.pop(0)
        pro+=[x for x in h if x not in pro and x not in old]; D.append('\n'.join(L).strip()+'\n')
    body='\n'.join(D); have=set(re.findall(r'#include "([^"]+)"',old))
    I=['all.h','functions.h','globals.h'] if full else []
    if not full:
        for a,t in items.items():
            H=gen.sib(gen.know(),a)
            for x in includes(t,H.cls if H else ''):
                if x not in I: I.append(x)
        if gen.know() and re.search(r'\b(?!return\b)[A-Za-z_]\w*\(',body): I.append('functions.h')
        I.append('globals.h')
    I=[f'#include "{x}"' for x in I if x not in have]
    if not old: return '\n'.join(I)+'\n\n'+('\n'.join(pro)+'\n\n' if pro else '')+body
    L=old.rstrip('\n').split('\n'); i=max([k for k,x in enumerate(L) if x.startswith('#include')],default=-1)+1
    depth=0; cut=[k for k,x in enumerate(L[:i])]
    return '\n'.join(L[:i]+I+L[i:])+'\n\n'+('\n'.join(pro)+'\n\n' if pro else '')+body
def remove(t,new):
    """the text without the definition that `new` replaces"""
    b=t.encode(); r=gen.PA.parse(b).root_node; h=next((z for z in new.split('\n') if z and not z.startswith('extern') and z.rstrip()[-1:]!=';'),'')
    hb=(h+'\n{}').encode(); fn=lambda n:next((x for x in walk(n) if x.type=='function_declarator'),None)
    def sig(n,b):
        f=fn(n)
        if f is None: return None
        nm=re.sub(r'\s','',b[f.child_by_field_name('declarator').start_byte:f.child_by_field_name('declarator').end_byte].decode('utf8','replace')).split('::'); P=f.child_by_field_name('parameters')
        ty=[re.sub(r'\s|const|\w+$|glitch::|core::|gameswf::|video::|scene::','',re.sub(r'=.*','',b[p.start_byte:p.end_byte].decode('utf8','replace'))) for p in P.named_children if p.type.endswith('declaration')]
        return nm[-1],nm[-2:-1],len(ty),ty
    w=next((sig(n,hb) for n in walk(gen.PA.parse(hb).root_node) if n.type=='function_definition'),None)
    if not w: return None
    C=[(n,sig(n,b)) for n in walk(r) if n.type=='function_definition']; C=[(n,q) for n,q in C if q and q[0]==w[0] and q[2]==w[2] and (not q[1] or q[1]==w[1])]
    if len(C)>1: C=[x for x in C if x[1][3]==w[3]]
    if len(C)!=1: return None
    n=C[0][0]; return re.sub(r'\n{3,}','\n\n',(b[:n.start_byte]+b[n.end_byte:]).decode('utf8','replace'))
def walk(n):
    yield n
    for c in n.named_children: yield from walk(c)
def store(x):
    """puts identical functions of one file into it; -> (file, stored addresses, refused {address: why})"""
    f,items,own=x; p=S+'/'+f; no={}
    if not items: return f,[],no,None
    old=open(p).read() if os.path.exists(p) else ''
    F=fresh(); W=sorted(set(own)|{y for a in items for y in gen.sibs(a)})
    base=[]
    if old:
        r=F.file(old,W)
        if isinstance(r,str): return f,[],{a:'the file itself does not compile: '+r[:200] for a in items},None
        base=[a for a in r if r[a][0]]
    it=dict(items); G0=[a for a in base if a in items]
    for a in list(it):
        if a in base: it.pop(a)
        elif old and a in r: # a version that is not identical stands there: out with it
            q=remove(old,it[a])
            if q is None: no[a]='older version not found in the file'; it.pop(a)
            else: old=q
    if G0 and not it: return f,G0,no,None
    for a in list(it):
        e=g.style(it[a])
        if e: no[a]='style: '+e[0]; it.pop(a)
    for _ in range(12):
        if not it: return f,G0,no,None
        t=assemble(old,it,False); M=F.file(t,W)
        if isinstance(M,str):
            m=re.match(r'(\d+): error',M) or re.search(r'\n(\d+): error',M); L=t.split('\n')[:int(m[1])] if m else []; hit=None; pos=-1
            for a in it:
                h=next((z for z in it[a].split('\n') if z and not z.startswith('extern') and z.rstrip()[-1:]!=';'),'')
                if h in L:
                    q=len(L)-1-L[::-1].index(h)
                    if q>pos: hit,pos=a,q
            if hit is None:
                for a in it: no[a]='in the file: '+M[:200]
                return f,G0,no,None
            no[hit]='in the file: '+M[:200]; it.pop(hit); continue
        lost=[a for a in base if not(a in M and M[a][0])]
        if lost:
            for a in it: no[a]='would spoil a finished function'
            return f,G0,no,None
        bad=[a for a in it if not(a in M and M[a][0])]
        if not bad: break
        for a in bad: no[a]='not identical inside the file'; it.pop(a)
    else: return f,G0,no,None
    d='/dev/shm/9mm/t/au%d/'%os.getpid()+os.path.dirname(f); os.makedirs(d,exist_ok=True); q=d+'/'+os.path.basename(f); G=[a for a in M if M[a][0]]; e=''
    for full in(False,True): # the same with the headers that the file names itself, ordinary comparer
        t=assemble(old,it,full); open(q,'w').write(t); R=m9.match(q,S+'/include',G); bad=[a for a in G if not R[a][0]]
        if not bad: break
        if not isinstance(R[bad[0]][2],str): break
        e=R[bad[0]][2][:300]
    if any(a in base for a in bad) or len(bad)>len(G)//2:
        for a in it: no[a]='last check: '+e
        return f,G0,no,None
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p+'.tmp','w').write(t); os.rename(p+'.tmp',p); return f,[a for a in G if a not in bad],no,None
def main(mx=100000,N=10**9):
    d=g.W(); d.execute('create table if not exists held(addr integer primary key,text text,key integer,at real)')
    fast.build(); typed.build(); gen.know(); I=t9.info(); gen.sibs(I['A'][0])
    busy={r['file'] for r in d.execute("select file from unit where state='claimed'")}
    R={r['addr']:r for r in d.execute('select * from fn')}
    L=[a for a,r in R.items() if (r['bm'] or 0)<1 and r['state']!='claimed' and r['size']<=mx]; L=sorted({gen.sibs(a)[0] for a in L}); random.seed(int(time.time())); random.shuffle(L); L=L[:N]
    L.sort(key=lambda a:I['NEXT'][a]-a); ALL={}
    for i in range(0,len(L),1200): # stored after every slice, so that a fault costs little
        if os.path.exists(t9.R+'/NOAUTO'): return
        try: part(L[i:i+1200],ALL)
        except Exception as z: import traceback; print('slice',i,traceback.format_exc()[-900:])
        sys.stdout.flush(); pickle.dump(ALL,open(P+'.tmp','wb')); os.rename(P+'.tmp',P)
def part(L,ALL):
    t0=time.time(); d=g.W(); I=t9.info(); busy={r['file'] for r in d.execute("select file from unit where state='claimed'")}
    R={r['addr']:r for r in d.execute('select * from fn')}; C=[L[i::max(1,len(L)//40)] for i in range(max(1,len(L)//40))]; X={}
    with Pool(int(os.environ.get("N",6))) as p:
        for o in p.imap_unordered(job,C):
            for a,b,w,dr in o: X[a]=(b,w,dr)
        t1=time.time(); ok={a:b for a,(b,w,dr) in X.items() if b and b[0]}
        for r in d.execute('select * from held').fetchall():
            if r['addr'] not in ok and r['addr'] in R and (R[r['addr']]['bm'] or 0)<1: ok[r['addr']]=(True,1.0,'',r['text'],r['key'],[r['addr']])
        G=collections.defaultdict(dict); hold={}; U={r['unit']:r['file'] for r in d.execute('select unit,file from unit')}
        FK={}
        def target(a):
            r=R.get(a) or next((R[x] for x in gen.sibs(a) if x in R),None)
            return (r['file'] or U.get(r['unit'])) if r else None
        for a,b in ok.items():
            f=target(a); k=b[4]
            if not f: continue
            if k:
                kr=R.get(k)
                if kr and (kr['bm'] or 0)>=1 and kr['file']: f=kr['file']
                elif k in ok or gen.sibs(k)[0] in ok: k=k if k in ok else gen.sibs(k)[0]; FK[a]=k; continue
                else: hold[a]=(b[3],k); continue
            G[f][a]=gen.names(b[3])
        for a,k in FK.items():
            f=next((f for f in G if k in G[f]),None) or target(k)
            if f: G[f][a]=gen.names(ok[a][3])
        for f in list(G):
            if f in busy: G.pop(f)
        won=[]; no={}; FA=collections.defaultdict(list)
        for a,r in R.items():
            if r['file']: FA[r['file']].append(a)
        for f,A,n,M in p.imap_unordered(store,[(f,x,FA.get(f,[])) for f,x in sorted(G.items(),key=lambda y:-len(y[1]))]):
            no.update(n)
            if A:
                for a in A:
                    r=R.get(a)
                    if r is None: continue
                    if (r['bm'] or 0)<1: won.append(a); d.execute("update fn set state='pass',agent='auto',file=?,bm=1,why=null,ret=coalesce(ret,0),at=? where addr=?",(f,time.time(),a))
                d.commit()
        with open(g.R/'tools/git.lock','w') as l: fcntl.flock(l,2); g.git('add','-A','--','.'); g.git('commit','-q','-m',f'{len(won)} functions written by the translator, byte for byte')
    for a,(t,k) in hold.items(): d.execute('insert or replace into held values(?,?,?,?)',(a,t,k,time.time()))
    for a in won: d.execute('delete from held where addr=?',(a,))
    d.execute("update unit set state='done' where state='open' and unit not in(select unit from fn where state in('open','claimed'))"); d.commit()
    ALL.update({a:v for a,v in X.items() if not(v[0] and v[0][0])})
    Z=lambda A:sum(I['NEXT'][a]-a for a in A)
    print(time.strftime('%H:%M:%S',time.gmtime()),f'{len(L)} tried in {t1-t0:.0f} s, stored in {time.time()-t1:.0f} s: {len(ok)} identical alone, WON {len(won)} functions {Z(won)} bytes; waiting for their key function {len(hold)}; refused {len(no)}')
    print(collections.Counter(re.sub(r"'[^']*'|:.*",'',w)[:60] for w in no.values()).most_common(8))
    c=collections.Counter('identical' if v[0] and v[0][0] else 'near' if v[0] and v[0][1]>=.8 else 'built' if v[0] and v[0][1]>=0 else 'error' if v[0] else 'no: '+re.sub(r"(name|type|@cd|bug) .*",r'\1',v[1]) for v in X.values()); print(c.most_common(30))
    json.dump({hex(a):w for a,w in no.items()},open('/dev/shm/9mm/auto.no','w')); print(d.execute("select count(*),sum(size) from fn where bm=1").fetchone()[:])
if __name__=='__main__': main(*map(int,sys.argv[2:]))
