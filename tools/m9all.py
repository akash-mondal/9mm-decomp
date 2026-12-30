"""m9all.py [all]: compares every stored function byte for byte and writes the result into work.db (bm: 1 = identical, else share of equal instructions)"""
import sys,os,time,collections; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import nine as g,m9
from multiprocessing import Pool
def one(x):
    f,A=x
    try: return m9.match(g.SRC/f,INC,A)
    except Exception as e: return {a:(False,0.0,repr(e)[:300]) for a in A}
INC='/dev/shm/9mm/guard/src/include'
if __name__=='__main__':
    d=g.W(); L=collections.defaultdict(list)
    for r in d.execute("select addr,file from fn where state in('pass','partial','untested') and file is not null"): L[r['file']].append(r['addr'])
    g.t9.info(); m9.image(0,1); m9.tree(INC); t=time.time(); C=collections.Counter(); W=collections.Counter()
    with Pool(10) as p:
        for o in p.imap_unordered(one,L.items()):
            for a,(s,q,w) in o.items():
                z=g.t9.info()['NEXT'][a]-a; C['functions']+=1; C['bytes']+=z; C['identical']+=s; C['identical bytes']+=z*s; C['>=90%']+=q>=.9; C['>=50%']+=q>=.5; C['not built']+=isinstance(w,str)
                if isinstance(w,str): W[w[:170]]+=1
                d.execute('update fn set bm=? where addr=?',(1.0 if s else q,a))
            d.commit()
    print(dict(C),round(time.time()-t),'s')
    if len(sys.argv)>1: [print(n,k) for k,n in W.most_common(25)]
