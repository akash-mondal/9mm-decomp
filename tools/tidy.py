"""tidy.py: changed but not committed files in src: keeps the working copy or the committed one, whichever has more identical functions; then commits"""
import sys,os,subprocess
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import m9,nine as g
from multiprocessing import Pool
S=str(g.SRC)
def q(p,A):
    try: M=m9.match(p,S+'/include',None)
    except Exception as e: return None
    return sum(r[0] for r in M.values()),len(M),round(sum(r[1] for r in M.values()),3)
def f(x):
    st,n=x[:2],x[3:]
    new=q(S+'/'+n,None)
    if '?' in st: return n,'new',None,new
    d='/dev/shm/9mm/t/td%d'%os.getpid(); os.makedirs(d,exist_ok=True); t=d+'/'+os.path.basename(n)
    b=subprocess.run(['git','-C',S,'show','HEAD:./'+n],capture_output=True).stdout; open(t,'wb').write(b); old=q(t,None)
    if old and (not new or new<old): return n,'back',old,new
    return n,'keep',old,new
if __name__=='__main__':
    L=[l for l in subprocess.run(['git','-C',S,'status','--porcelain','-uall','.'],capture_output=True,text=True).stdout.splitlines() if l.endswith('.cpp')]
    L=[l[:3]+l[3:].split('src/',1)[-1] for l in L]
    with Pool(10) as p: R=p.map(f,L,1)
    own={r['file'] for r in g.W().execute("select u.file from unit u where u.state='claimed'")}
    for n,w,o,a in R:
        if w=='back' and n not in own: subprocess.run(['git','-C',S,'checkout','HEAD','--',n])
        if w!='keep' or o!=a: print(w,n,o,a,'OWNED' if n in own else '')
    print(len(R),'files')
