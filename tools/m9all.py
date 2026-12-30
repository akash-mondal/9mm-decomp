"""m9all.py [all] [fresh]: compares every stored function byte for byte and writes the result into work.db (bm: 1 = identical, else share of equal instructions).
A file is compiled again only when its text, a header it reaches or the comparing tools have changed (fresh: always)."""
import sys,os,time,collections,re,hashlib,pickle; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import nine as g,m9
from multiprocessing import Pool
def one(x):
    f,A=x
    try: return f,m9.match(g.SRC/f,INC,A)
    except Exception as e: return f,{a:(False,0.0,repr(e)[:300]) for a in A}
INC=str(g.SRC/'include'); MEM='/dev/shm/9mm/m9all.pkl'
RX=re.compile(rb'#\s*include\s*["<]([^">]+)[">]'); TXT={}
def text(p):
    if p not in TXT:
        try: b=open(p,'rb').read(); TXT[p]=(hashlib.md5(b).digest(),RX.findall(b))
        except OSError: TXT[p]=None
    return TXT[p]
def key(f,A,tool):
    h=hashlib.md5(tool+repr(sorted(A)).encode()); todo=[os.path.normpath(str(g.SRC/f))]; seen=set(todo)
    while todo:
        p=todo.pop(); t=text(p)
        if t is None: continue
        for i in t[1]:
            for d in(os.path.dirname(p),INC,str(g.SRC)):
                q=os.path.normpath(os.path.join(d,i.decode()))
                if text(q) is not None:
                    if q not in seen: seen.add(q); todo.append(q)
                    break
    for p in sorted(seen): h.update(p.encode()+(TXT[p] or (b'',))[0])
    return h.digest()
def save(mem):
    pickle.dump(mem,open(MEM+'.new%d'%os.getpid(),'wb')); os.replace(MEM+'.new%d'%os.getpid(),MEM)
def refresh(d,fresh=False,limit=0):
    """-> ({file: (key, {address: (identical, share, differences)})}, files compiled, files left). Saves every 30 s, so a run that is stopped loses nothing."""
    L=collections.defaultdict(list)
    for r in d.execute("select addr,file from fn where state in('pass','partial','untested') and file is not null"): L[r['file']].append(r['addr'])
    tool=b''.join(hashlib.md5(open(os.path.dirname(os.path.abspath(__file__))+'/'+x,'rb').read()).digest() for x in('m9.py','t9.py'))
    for r,_,F in sorted(os.walk(str(g.R/'stl/cinclude'))): tool+=b''.join(hashlib.md5(open(os.path.join(r,x),'rb').read()).digest() for x in sorted(F))
    try: mem={} if fresh else pickle.load(open(MEM,'rb'))
    except Exception: mem={}
    K={f:key(f,A,tool) for f,A in L.items()}; new=[(f,A) for f,A in L.items() if mem.get(f,(0,))[0]!=K[f]]
    g.t9.info(); m9.image(0,1); m9.tree(INC); t=s=time.time(); n=0
    with Pool(max(4,os.cpu_count()-2)) as p:
        for f,o in p.imap_unordered(one,new):
            mem[f]=(K[f],o); n+=1
            if time.time()-s>30: save(mem); s=time.time()
            if limit and time.time()-t>limit: p.terminate(); break
    mem={f:mem[f] for f in L if f in mem}; save(mem)
    return {f:x for f,x in mem.items() if x[0]==K[f]},n,len(new)-n # never an old result for a changed file
if __name__=='__main__':
    if not os.path.exists(INC+'/all.h'): sys.exit('no headers in '+INC)
    d=g.W(); t=time.time(); C=collections.Counter(); W=collections.Counter(); mem,n,left=refresh(d,'fresh' in sys.argv,int(os.environ.get('LIMIT','420')))
    for f,(_,o) in mem.items():
        for a,(s,q,w) in o.items():
            z=g.t9.info()['NEXT'][a]-a; C['functions']+=1; C['bytes']+=z; C['identical']+=s; C['identical bytes']+=z*s; C['>=90%']+=q>=.9; C['>=50%']+=q>=.5; C['not built']+=isinstance(w,str)
            if isinstance(w,str): W[w[:170]]+=1
            d.execute('update fn set bm=? where addr=?',(1.0 if s else q,a))
    d.commit()
    print(dict(C),n,'files compiled,',left,'left,',round(time.time()-t),'s')
    if 'all' in sys.argv: [print(n,k) for k,n in W.most_common(25)]
