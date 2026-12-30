"""linklib.py [LIB,..] [-v]: the C libraries of the program as whole linked files.
Every file of an official release is compiled whole, with the compiler and switches of the original (libs.py) and in its natural order, and goes
through the same strict comparison as our own files (link.py: link).  Result: notes/linked_libs.json {start: {name, end, lib, ...}}; the bytes that
the objects put into the program go to /dev/shm/9mm/linklib.pkl, which `link.py all` takes into its SHA-256 at the end."""
import sys,os,json,pickle,collections,bisect,shutil,glob; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,libs,libm,link
from multiprocessing import Pool
OUT='/dev/shm/9mm/linklib.pkl'
PROGRAMS={'example.c','minigzip.c','pngtest.c','lua.c','luac.c','print.c'} # of the releases, not of the libraries
def extent(N):
    """[start,end) of a file in the program, from the names of its functions"""
    I=t9.info(); o=link.orig(); A=I['A']; S=set(N); X=set(A); one=[o.L[n][0] for n in S if len(o.L.get(n,[]))==1 and o.L[n][0] in X]
    if not one: return None
    ix={a:k for k,a in enumerate(A)}; K=sorted(ix[a] for a in one); C=[[K[0]]]
    for k in K[1:]: C[-1].append(k) if k-C[-1][-1]<8 else C.append([k]) # a name can also belong to another library (zlib inside FreeType)
    c=max(C,key=len); lo,hi=c[0],c[-1]; here=lambda k:0<=k<len(A) and any(n in S for n in o.at[A[k]])
    while here(lo-1): lo-=1
    while here(hi+1): hi+=1
    return A[lo],I['NEXT'][A[hi]],sum(not here(k) for k in range(lo,hi+1))
GLU=t9.R+'/src/libs/glu' # the tessellator of SGI, compiled as C++ together with gameswf
label=lambda s:'glu/'+os.path.basename(s) if s.startswith(GLU) else 'gameswf/'+os.path.relpath(s,GW)
GW=t9.R+'/src/libs/gameswf/port'; GWX=['-DNDEBUG','-fno-exceptions','-fvisibility=hidden','-I'+t9.R+'/libs/zlib-1.2.3/zlib-1.2.3','-I'+t9.R+'/libs/freetype-2.3.7/freetype-2.3.7/include']
def files(lib):
    if lib=='ddhidlib': return sorted(glob.glob(HID+'/lib/*.m'))
    if lib=='tinyxml': return sorted(glob.glob(TXS+'/tiny*.cpp'))
    if lib=='gameswf': return sorted(glob.glob(GW+'/gameswf/*.cpp')+glob.glob(GW+'/gameswf/gameswf_as_classes/*.cpp')+glob.glob(GW+'/base/*.cpp')+[x for x in glob.glob(GLU+'/*.c') if not x.endswith(('memalloc.c','-heap.c'))])
    return [s for s in libm.LIBS[lib][0] if os.path.basename(s) not in PROGRAMS]
def names(s):
    """(file, original file, first own function): several files of the tree can lie in one unit of tu.json, when no template separates them"""
    try: d=link.m9.compile_(s,GW,GWX)
    except link.m9.GccError as e: return s,None,'does not compile: '+str(e)[:200]
    N=set(link.re.findall(r'^"?([^\s":]+)"?:',open(d+'/x.s').read(),link.re.M)); shutil.rmtree(d); o=link.orig(); U=json.load(open(t9.R+'/notes/tu.json')); W={a:u['id'] for u in U for a in u['strong']+u['init']}
    A=sorted(o.L[n][0] for n in N if len(o.L.get(n,[]))==1 and o.L[n][0] in W); c=collections.Counter(W[a] for a in A)
    if not c: return s,None,None
    i=c.most_common(1)[0][0]; return s,i,[a for a in A if W[a]==i]
def run_gameswf(x):
    s,i,S,E=x; nm=label(s); d=None
    try:
        d=link.m9.compile_(s,GW,GWX); U=json.load(open(t9.R+'/notes/tu.json')); u={**U[i],'start':S,'end':E}; u['init']=[a for a in u['init'] if S<=a<E]
        return (nm,(S,E),*link.link(u,d+'/x.o'))
    except Exception:
        import traceback; return nm,None,['bug: '+traceback.format_exc()[-500:]],{},{}
    finally:
        if d: shutil.rmtree(d,ignore_errors=True)
def gameswf(p):
    U=json.load(open(t9.R+'/notes/tu.json')); G=collections.defaultdict(list); R=[]; J=[]
    for s,i,A in p.imap_unordered(names,files('gameswf')):
        if i is None: R+=[(label(s),None,[A],{},{})] if A else []
        else: G[i].append((A[0],A[-1],s))
    for i,L in G.items():
        L.sort()
        for k,(a,z,s) in enumerate(L): J.append((s,i,a if k else U[i]['start'],L[k+1][0] if k+1<len(L) else U[i]['end']))
    return R+list(p.imap_unordered(run_gameswf,J))
TXS=t9.R+'/src/libs/tinyxml' # the public release altered like the one in the game
TXF=['-I'+t9.R+'/stl/cfortify','-isystem',t9.R+'/stl/include','-isystem',t9.R+'/stl/include/i386-apple-darwin11','-O3','-fPIC','-fno-exceptions','-fno-rtti','-msse3','-mtune=core2']
def named(s,d):
    """copies of the TinyXML files in the folder d that carry the file names of the original, which its assertions print.  They are read from the
    program every time and must not be stored: they can hold the name of a person."""
    b=link.orig().d
    for f in glob.glob(os.path.dirname(s)+'/tiny*'):
        n=os.path.basename(f)
        if n.endswith(('.cpp','.h')):
            m=link.re.search(rb'/[A-Za-z0-9_./-]*/'+link.re.escape(n.encode())+rb'\x00',b); open(d+'/'+n,'wb').write((b'#line 1 "'+m[0][:-1]+b'"\n' if m else b'')+open(f,'rb').read())
    return d+'/'+os.path.basename(s)
HID=libm.L+'/DDHidLib-1.1/DDHidLib-1.1'; HIDA=libm.L+'/new/astra-iohid'; HIDS=t9.R+'/src/libs/ddhidlib' # our declarations of what the library uses of Cocoa; the headers of Apple stay in libs/
def hid(s,d):
    """the folder d gets the headers for DDHidLib; the game has a version without the error macros of its vendor folder (no-nsx.h).  -> (source, switches)"""
    for h in ('Cocoa/Cocoa.h','Foundation/Foundation.h','IOKit/IOCFPlugIn.h','IOKit/IOKitLib.h','IOKit/IOTypes.h','IOKit/IOReturn.h','IOKit/hidsystem/IOHIDParameter.h','CoreFoundation/CoreFoundation.h'):
        os.makedirs(os.path.dirname(d+'/'+h),exist_ok=True); open(d+'/'+h,'w').write('#include "abi.h"\n')
    os.makedirs(d+'/IOKit/hid')
    for a,b in (('IOHIDKeys.h',)*2,('IOHIDUsageTables.h',)*2,('IOHIDLibObsolete.h','IOHIDLib.h')): shutil.copy(HIDA+'/'+a,d+'/IOKit/hid/'+b)
    open(d+'/DDHIdEvent.h','w').write('#import "DDHidEvent.h"\n'); shutil.copy(HIDS+'/abi.h',d); shutil.copy(HIDS+'/no-nsx.h',d+'/NSXReturnThrowError.h')
    n=os.path.basename(s); m=link.re.search(rb'/[A-Za-z0-9_./-]*/'+link.re.escape(n.encode())+rb'\x00',link.orig().d); q=d+'/'+n
    open(q,'wb').write((b'#line 1 "'+m[0][:-1]+b'"\n' if m else b'')+open(s,'rb').read()) # like named()
    return q,['-I'+d,'-I'+HID+'/lib','-Os','-mdynamic-no-pic','-mtune=core2','-msse3','-fno-strict-aliasing','-fno-regmove','-fnext-runtime','-fobjc-exceptions','-mconstant-cfstrings']
STATES=('',0,1,2,3,4,5,12,13,14,15,49,50) # where the compiler begins its search for a free register ('': as it comes); one for a whole file
def altered(s):
    """the file of a release as the game has it: src/libs/LIBRARY/NAME if it was altered there"""
    q=t9.R+'/src/libs/'+os.path.relpath(s,libm.L).split('-')[0]+'/'+os.path.basename(s); return q if os.path.exists(q) else s
def placed(q,w):
    """a copy of the file with its path in the original, read from the program (see named)"""
    n=os.path.basename(q); m=link.re.search(rb'/[A-Za-z0-9_./-]*/'+link.re.escape(n.encode())+rb'\x00',link.orig().d)
    if not m: return q
    open(w+'/'+n,'wb').write(b'#line 1 "'+m[0][:-1]+b'"\n'+open(q,'rb').read()); return w+'/'+n
def how(lib,s):
    """(start state, additional declarations) of a file, from notes/lib_decl.json"""
    x=DECL().get(key(lib,s),0); return tuple(x) if isinstance(x,list) else ('',x)
def key(lib,s): return lib+'/'+os.path.relpath(s,libm.L).split('/',2)[-1]
def DECL():
    try: return json.load(open(t9.R+'/notes/lib_decl.json'))
    except OSError: return {}
def extra(n,w):
    """GCC orders some tables by the running number of the declarations.  The system headers of the original declare more than ours; how many more is
    one number for a whole file, found with -scan and kept in notes/lib_decl.json"""
    if not n: return []
    open(w+'/more.h','w').write(''.join(f'extern int more_declarations_{i};\n' for i in range(n))); return ['-include',w+'/more.h']
def run(x):
    lib,s,n=(*x,None)[:3]
    if lib=='tinyxml':
        import tempfile
        with tempfile.TemporaryDirectory(dir='/dev/shm/9mm/t') as w: return run_(lib,s,named(s,w),TXF,link.m9.CC)
    if lib=='ddhidlib':
        import tempfile
        with tempfile.TemporaryDirectory(dir='/dev/shm/9mm/t') as w: return run_(lib,s,*hid(s,w),link.m9.G+'/cc1obj')
    import tempfile
    with tempfile.TemporaryDirectory(dir='/dev/shm/9mm/t') as w: k,n=how(lib,s) if n is None else n; return run_(lib,s,placed(altered(s),w) if lib=='mpc' else altered(s),[*libm.LIBS[lib][1],*libs.RECIPE[lib][1],*extra(n,w)],libs.RECIPE[lib][0],k)
def run_(lib,s,src,args,cc,start=''):
    nm=lib+'/'+(os.path.basename(s) if lib in('tinyxml','ddhidlib') else os.path.relpath(s,libm.L).split('/',2)[-1]); d,N=libm.comp(src,args,start,cc)
    if d is None: return nm,None,['does not compile: '+N[:200]],{},{}
    try:
        e=extent(N)
        if not e: return nm,None,[],{},{}
        u=dict(start=e[0],end=e[1],init=[],id=nm,name=nm)
        if lib=='tinyxml': # C++: the file is a unit of its own in tu.json, with a start-up routine
            q=max(json.load(open(t9.R+'/notes/tu.json')),key=lambda q:min(e[1],q['end'])-max(e[0],q['start'])); u.update(start=q['start'],end=q['end'],init=q['init']); e=(q['start'],q['end'])
        return (nm,e,*link.link(u,d+'/x.o'))
    except Exception:
        import traceback; return nm,None,['bug: '+traceback.format_exc()[-500:]],{},{}
    finally: shutil.rmtree(d,ignore_errors=True)
def scan(x): return x,run(x)
def main():
    v='-v' in sys.argv; A=[x for x in sys.argv[1:] if x not in('-v','-scan')]; L=A[0].split(',') if A else [*libs.RECIPE,'tinyxml','ddhidlib','gameswf']; L+=['glu']*('gameswf' in L); link.orig(); R=[]
    with Pool(4) as p:
        for r in p.imap_unordered(run,[(l,s) for l in L if l not in('gameswf','glu') for s in files(l)]):
            if r[1] or r[2]: R.append(r)
        if '-scan' in sys.argv: # which number of additional declarations makes an open file whole
            D=DECL(); S={key(l,s):(l,s) for l in L if l in libs.RECIPE for s in files(l)}; near={r[0]:len(r[2]) for r in R if r[1] and 0<len(r[2])<=int(os.environ.get('NEAR','12'))}; best={}
            def go(J):
                for (l,s,n),r in p.imap_unordered(scan,J,chunksize=4):
                    k=key(l,s); q=(len(r[2]),n[0]!='',n)
                    if q[0]<near[k] and (k not in best or str(q)<str(best[k][0]) and q[:2]<=best[k][0][:2] or q[:2]<best[k][0][:2]): best[k]=(q,r); print('  ',k,near[k],'->',q[0],'problems with start state',repr(n[0]),'and',n[1],'more declarations',flush=True)
            go([(*S[k],(z,0)) for z in STATES for k in near]); N=(*range(1,17),*range(20,64,4),80,100,128,160,200,233,256,300,377,450,512,610,750,900,1100)
            go([(*S[k],(z,n)) for n in N for k in near if not(k in best and not best[k][0][0]) for z in {'',best[k][0][2][0] if k in best else ''}])
            for k,((m,_,n),r) in best.items():
                if not m: D[k]=n[1] if n[0]=='' else list(n); R=[x for x in R if x[0]!=k]+[r]
            link.store(t9.R+'/notes/lib_decl.json',D)
        if 'gameswf' in L: R+=gameswf(p)
    R.sort(key=lambda r:r[1] or (0,)); ok=[r for r in R if not r[2]]
    for a,b in zip(R,R[1:]):
        if a[1] and b[1] and a[1][1]>b[1][0]: print('two files at one place:',a[0],b[0])
    for nm,e,bad,out,st in R:
        st={k:v for k,v in st.items() if k!='why'}; print(f"{'LINKED' if not bad else 'open  '} {nm:28} {e and hex(e[0])} {st}",'' if not bad else f'{len(bad)} problems'); 
        if bad: print('\n'.join('      '+x[:200] for x in bad[:99 if v else 4]))
    PS=t9.R+'/notes/libs_same.json'; SM=json.load(open(PS)); I=t9.info(); new=0
    for nm,e,bad,out,st in R: # the rule of link.py is stricter than that of libs.py: what is identical here counts there too
        if nm.startswith('gameswf'): continue
        for a in out:
            if a in I['F'] and str(a) not in SM: SM[str(a)]=[nm.split('/')[0],os.path.basename(nm),'']; new+=1
    if new: json.dump(SM,open(PS+'.new','w'),indent=0,sort_keys=True); os.replace(PS+'.new',PS); print(new,'more functions in libs_same.json')
    P=t9.R+'/notes/linked_libs.json'; J=json.load(open(P)) if os.path.exists(P) else {}; J={a:x for a,x in J.items() if x['lib'] not in L}
    J.update({str(r[1][0]):dict(name=r[0],end=r[1][1],lib=r[0].split('/')[0],**({'how':DECL()[r[0]]} if r[0] in DECL() else {}),**{k:v for k,v in r[4].items() if k!='why'}) for r in ok}); link.store(P,J)
    K=pickle.load(open(OUT,'rb')) if os.path.exists(OUT) else {}; K={n:x for n,x in K.items() if n.split('/')[0] not in L}; K.update({r[0]:r[3] for r in ok}); pickle.dump(K,open(OUT+'.new','wb')); os.replace(OUT+'.new',OUT)
    FN=t9.R+'/notes/lib_files.json'; Q=json.load(open(FN)) if os.path.exists(FN) else {}; Q={n:x for n,x in Q.items() if n.split('/')[0] not in L}; Q.update({r[0]:list(r[1]) for r in R if r[1]}); link.store(FN,Q) # every library file that has a place, linked or not
    print(len(ok),'of',len(R),'files linked;',sum(r[4]['functions'] for r in ok),'functions,',sum(r[4]['text'] for r in ok),'bytes of code,',sum(r[4]['data'] for r in ok),'bytes of data')
if __name__=='__main__': main()
