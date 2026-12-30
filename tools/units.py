"""units.py: the original source files as they are counted in public: tu.json, with the parts that belong to a library file (lib_files.json, linklib.py)
taken out and counted as files of their own.  Every function belongs to exactly one file."""
import os,sys,json,bisect; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import t9
def load(n,d):
    try: return json.load(open(t9.R+'/notes/'+n))
    except OSError: return d
def files():
    """[{start,end,name,functions,linked,kind}]; kind: 'own', 'start-up only' (nothing else of the file was used), 'library', 'gameswf'"""
    I=t9.info(); U=load('tu.json',[]); LF=sorted((x[0],x[1],n) for n,x in load('lib_files.json',{}).items()); LL={x['name'] for x in load('linked_libs.json',{}).values()}; LK={int(a) for a in load('linked.json',{})}; ST={int(a) for a in load('start.json',{})}
    for a,b in zip(LF,LF[1:]): assert a[1]<=b[0],('two library files at one place',a,b)
    B=[x[0] for x in LF]; L={x[2]:[] for x in LF}; T={u['start']:[] for u in U}; X=[u['start'] for u in U]
    for a in I['A']:
        k=bisect.bisect_right(B,a)-1
        if k>=0 and a<LF[k][1]: L[LF[k][2]].append(a)
        else: T[X[bisect.bisect_right(X,a)-1]].append(a)
    o=[dict(start=s,end=e,name=n,functions=L[n],linked=n in LL,kind='gameswf' if n.startswith('gameswf/') else 'library') for s,e,n in LF if L[n]]; cut={X[bisect.bisect_right(X,s)-1] for s,e,n in LF}|{X[bisect.bisect_right(X,e-1)-1] for s,e,n in LF}
    for u in U:
        A=T[u['start']]
        if not A: continue
        c=u['start'] in cut; o.append(dict(start=A[0] if c else u['start'],end=u['end'],name=u['name'],functions=A,linked=not c and u['start'] in LK,kind='start-up only' if u['start'] in ST else 'own'))
    o.sort(key=lambda x:x['start']); assert sum(len(x['functions']) for x in o)==len(I['A']) and len({x['start'] for x in o})==len(o); return o
def count(F=None):
    F=F or files(); k=lambda t:sum(x['linked'] and x['kind'] in t for x in F)
    return dict(files=len(F),linked=k(('own','start-up only','library','gameswf')),own=k(('own',)),startup=k(('start-up only',)),library=k(('library',)),gameswf=k(('gameswf',)))
if __name__=='__main__': print(count())
