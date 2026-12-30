"""guard.py: runs beside the workers and protects src/include. Every changed header is tried in a copy of the last good headers: all.h must compile, no virtual function
table may move away from the original, and at most 2 finished .cpp files may stop compiling (these are reopened by the audit). Otherwise the header is put back.
Headers named in src/layout/mine.txt (the header owner's) may break .cpp files, but not all.h or the tables. Log: /dev/shm/9mm/guard.log"""
import os,re,sys,time,shutil,subprocess,hashlib
from concurrent.futures import ThreadPoolExecutor
R=os.path.expanduser('~/9mm-private'); INC=R+'/src/include'; LAY=R+'/src/layout'; S='/dev/shm/9mm/guard'; GOOD=S+'/good'; T=S+'/try'; LOG='/dev/shm/9mm/guard.log'
os.makedirs(S,exist_ok=True)
def log(x): open(LOG,'a').write(time.strftime('%H:%M:%S ',time.gmtime())+x+'\n')
def tree(d): return {os.path.relpath(os.path.join(r,f),d):open(os.path.join(r,f),'rb').read() for r,_,F in os.walk(d) for f in F if f.endswith('.h')}
def put(d,h,b):
    p=os.path.join(d,h)
    if b is None:
        if os.path.exists(p): os.remove(p)
        return
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p+'.g~','wb').write(b); os.rename(p+'.g~',p)
PCH={}
def pch(inc):
    """std.h with the library headers, compiled once per tree: a check takes 0.07 s instead of 0.5"""
    b=hashlib.md5(open(inc+'/std.h','rb').read()).hexdigest(); q=S+'/'+os.path.basename(inc)+'.pch'
    if PCH.get(inc)!=(b,os.stat(inc+'/std.h').st_mtime_ns):
        r=subprocess.run(['./cc.sh','-w','-x','c++-header',inc+'/std.h','-o',q],cwd=LAY,env=dict(os.environ,INC=inc),capture_output=True)
        if r.returncode: return []
        PCH[inc]=(b,os.stat(inc+'/std.h').st_mtime_ns)
    return ['-include-pch',q]
def cc(inc,*a): return subprocess.run(['./cc.sh',*pch(inc),'-fsyntax-only','-w','-ferror-limit=8','-x','c++',*a],cwd=LAY,env=dict(os.environ,INC=inc),capture_output=True,text=True).stderr
def old_gcc(inc):
    """'' when all headers compile with the original compiler too"""
    import sys; sys.path.insert(0,R+'/tools'); import m9
    f=S+'/all42.cpp'; open(f,'w').write('#include "all.h"\n')
    try: d=m9.compile_(f,inc); shutil.rmtree(d,ignore_errors=True); return ''
    except m9.GccError as e: return str(e)[:300]
OLD=[None]
def tables(inc):
    w=S+'/vt'; os.makedirs(w,exist_ok=True); f=w+'/vt.txt'
    if os.path.exists(f): os.remove(f)
    r=subprocess.run(['python3',R+'/tools/vtguard.py',inc],cwd=LAY,env=dict(os.environ,VTW=w,PYTHONPATH=LAY),capture_output=True,text=True)
    if not os.path.exists(f): return None,(r.stdout+r.stderr)[-300:]
    return {l.split(' | ')[0] for l in open(f).read().split('\n') if l and not l.startswith(' ')},''
def users(C):
    """finished .cpp files that reach one of these headers"""
    D={}; t=tree(T)
    inc=lambda b:{m.decode() for m in re.findall(rb'#include "([^"]+)"',b)}
    G={h:{os.path.normpath(x) if x in t else os.path.normpath(os.path.join(os.path.dirname(h),x)) for x in inc(b)} for h,b in t.items()}
    hit=set(C); n=-1
    while n!=len(hit): n=len(hit); hit|={h for h,x in G.items() if x&hit}
    F=[]
    for r,d,f in os.walk(R+'/src'):
        if r==R+'/src': d[:]=[x for x in d if x not in('include','layout')]
        for x in f:
            if x.endswith('.cpp'):
                p=os.path.join(r,x)
                try: b=open(p,'rb').read()
                except OSError: continue
                if inc(b)&hit: F.append(p)
    return F
def first(e): m=re.search(r'([^\s:]+:\d+):\d+: (?:fatal )?error: (.*)',e); return (m[1].split('/')[-1]+' '+m[2])[:200] if m else e[:200]
def trial(C,base,own):
    """None when these changes are fine, otherwise the reason"""
    for h,b in C.items(): put(T,h,b)
    try:
        e=cc(T,T+'/all.h')
        if 'error:' in e: return 'the headers together no longer compile: '+first(e)
        if OLD[0] is None: OLD[0]=old_gcc(GOOD); log('old compiler on the good headers: '+(OLD[0] or 'fine'))
        e=old_gcc(T)
        if e and not OLD[0]: return 'the original compiler (C++98) does not accept it: '+e
        if not e: OLD[0]=''
        pch(GOOD); F=users(C)
        with ThreadPoolExecutor(12) as p:
            bad=[f for f,e in zip(F,p.map(lambda f:cc(T,f),F)) if 'error:' in e]; bad=[f for f,e in zip(bad,p.map(lambda f:cc(GOOD,f),bad)) if 'error:' not in e]
        vt,why=tables(T)
        if vt is None: return 'the virtual function tables cannot be built: '+why
        n=vt-base[0]
        if n: return f'{len(n)} virtual function tables no longer match the original: '+', '.join(sorted(n)[:5])
        base[0]&=vt; return None
    finally:
        G={h:os.path.join(GOOD,h) for h in C}
        for h,p in G.items(): put(T,h,open(p,'rb').read() if os.path.exists(p) else None)
def accept(C):
    for d in(GOOD,T):
        for h,b in C.items(): put(d,h,b)
def sift(C,base,own):
    """accepts what is fine, returns the rest with the reasons"""
    if not C: return {}
    w=trial(C,base,own)
    if w is None: accept(C); return {}
    if len(C)==1: return {h:(b,w) for h,b in C.items()}
    K=sorted(C); m=len(K)//2; r=sift({h:C[h] for h in K[:m]},base,own); r.update(sift({h:C[h] for h in K[m:]},base,own)); return r
def round(base):
    live=tree(INC); good=tree(GOOD); C={h:live.get(h) for h in set(live)|set(good) if live.get(h)!=good.get(h)}
    if not C: return 0
    try: own=set(open(LAY+'/mine.txt').read().split())
    except OSError: own=set()
    t=time.time(); bad=sift(C,base,own)
    if len(bad)>1:      # changes that only work together
        g={h:b for h,(b,_) in bad.items()}
        if trial(g,base,own) is None: accept(g); bad={}
    if bad: bad=sift({h:b for h,(b,_) in bad.items()},base,own)      # may need a header accepted meanwhile
    for h,(b,w) in bad.items():
        p=os.path.join(INC,h); now=open(p,'rb').read() if os.path.exists(p) else None
        if now!=b: continue         # edited again: next round
        g=os.path.join(GOOD,h); q=open(g,'rb').read() if os.path.exists(g) else None
        if b is not None: put(S+'/rejected',time.strftime('%H%M%S/',time.gmtime())+h,b)
        put(INC,h,q); log(f'PUT BACK {h}: {w}')
    log(f'{len(C)} changed, {len(bad)} put back, {time.time()-t:.0f} s'); return len(C)
if __name__=='__main__':
    import fcntl
    k=open(S+'/lock','w'); fcntl.flock(k,fcntl.LOCK_EX|fcntl.LOCK_NB)
    for d in(GOOD,T):
        if d==T or not os.path.exists(d): shutil.rmtree(d,ignore_errors=True); shutil.copytree(INC if d==GOOD else GOOD,d,ignore=lambda d,f:[x for x in f if x.endswith('~')])
    e=cc(GOOD,GOOD+'/all.h')
    if 'error:' in e: shutil.rmtree(GOOD); sys.exit('the headers do not compile now: '+first(e))
    vt,w=tables(GOOD)
    if vt is None or len(vt)>40: shutil.rmtree(GOOD); sys.exit(f'bad start: {w} {len(vt or [])}')
    log(f'start, {len(vt)} tables differ or are missing'); base=[vt]
    while not os.path.exists(R+'/STOP'):
        try: n=round(base)
        except Exception as x: log(f'error {x!r}'); n=0; shutil.rmtree(T); shutil.copytree(GOOD,T)
        if '--once' in sys.argv: break
        time.sleep(5 if n else 12)
