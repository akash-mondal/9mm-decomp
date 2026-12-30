"""bulk.py MAXSIZE N [seed]: first guess of the translator for many open functions, 14 at a time; result /dev/shm/9mm/bulk.json"""
import sys,os,json,random,collections,time,re
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import typed,gen,fast,nine as g
F=None
def job(L):
    global F
    if F is None or F.d!=os.path.realpath(fast.O+'/now'): F=fast.Fast()
    T=typed.get(L); o=[]
    for a in L:
        C,why=gen.cands(a,T[a]) if a in T else ([], 'no draft'); b=None
        for t in C:
            r=F.score(t,[a]); n=0
            while isinstance(r,str) and n<5:
                t2=gen.repair(t,r); n+=1
                if not t2 or t2==t: break
                t=t2; r=F.score(t,[a])
            if not isinstance(r,str) and not r[a][0] and 'dword ptr [0x1000' in str(r[a][2]):
                z=gen.keystub(a)
                if z:
                    r2=F.score(t+z[0],[a])
                    if not isinstance(r2,str) and r2[a][1]>r[a][1]: r=r2; t=t+'// KEY %x\n'%(z[1] or 0)
            r=(False,-1,r) if isinstance(r,str) else r[a]
            if b is None or r[0] or r[1]>b[0][1]: b=(r,t)
            if r[0]: break
        o.append((a,b[0][0],b[0][1],str(b[0][2])[:700] if not b[0][0] else '',b[1],why) if b else (a,False,-2,'','',why))
    return o
if __name__=='__main__':
    mx=int(sys.argv[1]); N=int(sys.argv[2]); random.seed(int(sys.argv[3]) if len(sys.argv)>3 else 1); d=g.W()
    L=[r[0] for r in d.execute("select addr from fn where state in('open','partial','untested') and size<=?",(mx,))]; random.shuffle(L); L=L[:N]; t=time.time(); gen.know(); g.t9.info()
    C=[L[i:i+20] for i in range(0,len(L),20)]; R=[]
    with Pool(14) as p:
        for o in p.imap_unordered(job,C): R+=o
    json.dump(R,open('/dev/shm/9mm/bulk.json','w')); I=g.t9.info()
    ok=[r for r in R if r[1]]; print(len(R),'functions,',len(ok),'identical,',sum(I['NEXT'][r[0]]-r[0] for r in ok),'bytes;',round(time.time()-t,1),'s')
    print('built, not identical',sum(r[2]>=0 and not r[1] for r in R),'does not compile',sum(r[2]==-1 for r in R),'not translated',sum(r[2]==-2 for r in R))
    c=collections.Counter(r[5] for r in R if r[2]==-2); print(c.most_common(40))
    c=collections.Counter(re.sub(r"'[^']*'|‘[^’]*’","X",re.sub(r'^[\d:]+ ','',r[3].split('\n')[0]))[:110] for r in R if r[2]==-1); print('\n'.join(map(str,c.most_common(25))))
