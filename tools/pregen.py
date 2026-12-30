# pregen.py: test inputs for every function that has to be written, kept in memory. again=1 repeats the weak ones with more time
import sys,time,json,os,random
import t9,todo
from multiprocessing import Pool
I=t9.info(); again=len(sys.argv)>1 and sys.argv[1]=='again'; F=float(sys.argv[2]) if len(sys.argv)>2 else 1.2
def weak(g): return 'error' in g or not g.get('inputs') or g['covered']<g['blocks'] or g['killed']<.7*g['mutants']
def f(a):
    z=I['NEXT'][a]-a; p=f'{t9.CORP}/{a:08x}.json'; s=F*max(1,min(5,z/250))
    if os.path.exists(p):
        old=json.load(open(p))
        if not again or not weak(old): return 0
        keep={e:open(p[:-5]+e,'rb').read() for e in('.job','.in') if os.path.exists(p[:-5]+e)}
        g=t9.gen(a,s,True); sc=lambda g:(0 if 'error' in g or not g.get('inputs') else g['covered']/g['blocks']+.5*g['killed']/max(1,g['mutants']))
        if sc(g)<sc(old):
            for e,b in keep.items(): open(p[:-5]+e,'wb').write(b)
            json.dump(old,open(p,'w'))
        return 1
    t9.gen(a,s); return 1
if __name__=='__main__':
    os.nice(12); A=sorted((a for a in I['A'] if todo.cls(a) in('own','template/inline')),key=lambda a:I['NEXT'][a]-a); t=time.time()
    with Pool(14) as p:
        for i,_ in enumerate(p.imap_unordered(f,A,2)):
            if i%500==0: print(i,len(A),round(time.time()-t),flush=True)
    print('done',round(time.time()-t))
