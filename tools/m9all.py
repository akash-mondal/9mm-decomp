"""m9all.py [all] [fresh]: compares every stored function byte for byte and writes the result into work.db (bm: 1 = identical, else share of equal instructions).
A file is compiled again only when its text, a header it reaches or the comparing tools have changed (fresh: always)."""
import sys,os,time,collections,re,hashlib,pickle; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import nine as g,m9
from multiprocessing import Pool
SM='/dev/shm/9mm/m9st.pkl'; ST={} # file: (hash of the preprocessed text, {address: start state that fits}); saves most compilations of a recheck
def pre(f,A):
    """hash of what the compiler really sees: a changed remark or an unused header does not count"""
    import subprocess,tempfile,shutil
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); src=str(g.SRC/f); i=m9.tree(INC); G=m9.G; R=m9.R; a=sorted(A)[len(A)//2]
    try:
        open(d+'/x.cpp','w').write(f'#line 1 "{os.path.basename(src)}"\n'+m9.conv(open(src,errors='replace').read()))
        r=subprocess.run([m9.CC,'-E','-quiet',*m9.FL,*m9.options(a),*m9.pic_options(a),'-nostdinc','-isystem',G+'/include','-isystem',R+'/stl/include','-isystem',R+'/stl/include/i386-apple-darwin11','-isystem',R+'/stl/cinclude','-isystem',R+'/libs/boost-1.40.0/boost_1_40_0','-I'+i,'-I'+os.path.dirname(os.path.abspath(src)),'-include',m9.D+'/pre.h',d+'/x.cpp'],capture_output=True,timeout=60,cwd=d)
        if r.returncode or len(r.stdout)<100: return None
        return hashlib.md5(b'\n'.join(l for l in r.stdout.split(b'\n') if l.strip() and not re.match(rb'# \d+ ',l))+repr(sorted(A)).encode()).digest()
    finally: shutil.rmtree(d,ignore_errors=True)
def match(f,A,known,was):
    """m9.match, but first only with the start states that fitted before; the full search follows for new functions and for those that would be lost"""
    o={a:r+(0,) for a,r in m9.match1(g.SRC/f,INC,A,(),0).items()}; F=lambda x:re.sub(r'\b(e?[abcd]x|[abcd]l|e?[sd]i)\b','R',re.sub(r'^\S+ ','',x)); lo=m9.loose
    def open_(): return [a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and (any(len(x)==len(y) and [F(v) for v in x]==[F(v) for v in y] for _,x,y in r[2]) or sorted(lo(F(v)) for d in r[2] for v in d[1])==sorted(lo(F(v)) for d in r[2] for v in d[2]))]
    def go(k,L):
        for a,r in m9.match1(g.SRC/f,INC,L,(),k).items():
            if (r[0],r[1])>(o[a][0],o[a][1]): o[a]=r+(k,)
    for k in sorted({known[a] for a in A if known.get(a)}):
        L=[a for a in open_() if known.get(a)==k]
        if L: go(k,L)
    for k in m9.STARTS[1:]:
        L=[a for a in open_() if a not in known or a in was]
        if not L: break
        go(k,L)
    L=[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and r[1]>.5]
    if L:
        go(m9.FLIP,L)
        for k in m9.STARTS[1:]:
            w=set(open_()); L=[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and (r[1]>.95 or a in w and r[1]>.8)]
            if not L: break
            go(k+m9.FLIP,L)
    return {a:r[:3] for a,r in o.items()},{a:r[3] for a,r in o.items()}
def one(x):
    f,A,old,was=x
    try:
        h=pre(f,A)
        if h and old and old[0]==h: return f,None,None
        o,k=match(f,A,old[1] if old else {},was); return f,o,(h,k)
    except Exception as e: return f,{a:(False,0.0,repr(e)[:300]) for a in A},None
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
    """one run at a time: a second one waits and then finds the work done"""
    import fcntl
    with open('/dev/shm/9mm/m9all.lock','w') as l: fcntl.flock(l,2); return refresh_(d,fresh,limit)
def refresh_(d,fresh,limit):
    """-> ({file: (key, {address: (identical, share, differences)})}, files compiled, files left). Saves every 30 s, so a run that is stopped loses nothing."""
    L=collections.defaultdict(list)
    for r in d.execute("select addr,file from fn where state in('pass','partial','untested') and file is not null"): L[r['file']].append(r['addr'])
    tool=b''.join(hashlib.md5(open(os.path.dirname(os.path.abspath(__file__))+'/'+x,'rb').read()).digest() for x in('m9.py','t9.py'))
    for r,_,F in sorted(os.walk(str(g.R/'stl/cinclude'))): tool+=b''.join(hashlib.md5(open(os.path.join(r,x),'rb').read()).digest() for x in sorted(F))
    try: mem={} if fresh else pickle.load(open(MEM,'rb'))
    except Exception: mem={}
    try: ST.update({} if fresh else pickle.load(open(SM,'rb')))
    except Exception: pass
    tk=hashlib.md5(tool).digest(); ST.pop('@',None) if ST.get('@')==tk else ST.clear() # other comparing tools: everything again
    was={r[0] for r in d.execute('select addr from fn where bm=1')}
    K={f:key(f,A,tool) for f,A in L.items()}; new=[(f,A,ST.get(f) if f in mem else None,was&set(A)) for f,A in L.items() if mem.get(f,(0,))[0]!=K[f]]
    def sv(): save(mem); pickle.dump({**ST,'@':tk},open(SM+'.new%d'%os.getpid(),'wb')); os.replace(SM+'.new%d'%os.getpid(),SM)
    g.t9.info(); m9.image(0,1); m9.tree(INC); t=s=time.time(); n=0
    with Pool(int(os.environ.get('N',8))) as p:
        for f,o,k in p.imap_unordered(one,new):
            mem[f]=(K[f],o if o is not None else mem[f][1]); n+=1
            if k: ST[f]=k
            if time.time()-s>30: sv(); s=time.time()
            if limit and time.time()-t>limit: p.terminate(); break
    mem={f:mem[f] for f in L if f in mem}; sv()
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
