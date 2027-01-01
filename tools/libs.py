"""libs.py [LIB,LIB] [-v]: the open-source libraries of the program, built from their official releases with the compiler and switches of the original,
and compared byte for byte.  Every file is compiled whole.  A function counts when it is identical in the natural order of its file, or with
another start of the scratch register search (PEEP_START 0-5): that state is left over from the functions before it in the file, and the original
file had some functions that the linker removed or that we do not have.  Result: notes/libs_same.json {address: [library, file, start]}."""
import sys,os,json,collections; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import libm,t9
from multiprocessing import Pool
Q=os.environ.get("QS",""); G40=t9.R+"/gcc40/b/gcc/cc1.q"; G42=t9.R+"/gcc42v/goff/b/gcc/cc1"; # like gcc42, with jump tables in the code (HAVE_AS_GOTOFF_IN_DATA 0, the assembler of the original)
if Q: G42=libm.m9.G+"/cc1"+Q
FO=["-I"+t9.R+"/stl/cfortify"]; C=[*FO,"-mdynamic-no-pic","-mtune=core2","-msse3"]
RECIPE={'freetype':(G40,[*FO,'-std=c99','-O3','-mdynamic-no-pic','-msse3','-U__APPLE__']),   # GCC 4.0.1, without the Carbon part (ftmac.c)
 'lua514':(G42,['-O3','-fno-regmove',*C]),'libpng':(G42,['-Os',*C]),'zlib':(G42,['-Os',*FO,'-fPIC','-mtune=core2','-msse3']),'mpc':(G42,['-Os',*C[:-1]])}
_res=t9.resolve
def resolve(n): # functions that only removed functions call: an address that nothing in the original has, so a function that really uses one never counts
    r=_res(n); return r if r is not None else 0x7f000000+16*(hash(n)&0xfffff)
t9.resolve=resolve
def run(x):
    lib,s,st=x; cc,f=RECIPE[lib]
    if st=='nu': import linklib; s=linklib.altered(s); f=[*f,'-fno-unit-at-a-time']; st='' # functions in the order of the file: a second build of one Musepack file
    I=t9.info(); d,N=libm.comp(s,[*libm.LIBS[lib][1],*f],st,cc); o={}
    if d is None: return x,{},N
    try:
        for n in dict.fromkeys(N):
            a=I['N2A'].get(n)
            if a is None: continue
            try: r=libm.m9.compare(a,I['NEXT'][a]-a,t9.link(d+'/x.o',n)); o[a]=(r[0],r[1],r[2] if not r[0] else '')
            except Exception as e: o[a]=(False,0,str(e)[:200])
    finally: libm.shutil.rmtree(d)
    return x,o,None
def main():
    v='-v' in sys.argv; A=[x for x in sys.argv[1:] if x!='-v']; L=A[0].split(',') if A else list(RECIPE); P=t9.R+"/notes/libs_same.json"+Q
    J=[(l,s,k) for l in L for s in libm.LIBS[l][0] for k in ('',0,1,2,3,4,5,*(['nu'] if l=='mpc' else []))]; B={}; I=t9.info(); z=lambda a:I['NEXT'][a]-a
    with Pool(14) as p:
        for x,o,e in p.imap_unordered(run,J):
            if e and x[2]=='': print('  does not compile:',x[0],os.path.basename(x[1]),e[:150].replace(t9.R,''))
            for a,r in o.items():
                q=(r[0],r[1],x[2]=='',x[0],os.path.basename(x[1]),x[2],r[2])
                if a not in B or q[:3]>B[a][:3]: B[a]=q
    try: S=json.load(open(P))
    except OSError: S={}
    S={a:x for a,x in S.items() if x[0] not in L}; S.update({str(a):[q[3],q[4],q[5]] for a,q in B.items() if q[0]}); json.dump(S,open(P,'w'),indent=0,sort_keys=True)
    for l in L:
        R={a:q for a,q in B.items() if q[3]==l}; k=[a for a in R if R[a][0]]
        print(f'{l}: {len(k)} of {len(R)} functions, {sum(map(z,k))} of {sum(map(z,R))} bytes; {sum(R[a][2] for a in k)} in the natural order of the file')
    print('all:',len(S),'functions,',sum(z(int(a)) for a in S),'bytes')
    if v: [print('  ',hex(a),I['F'][a][0],q[4],z(a),round(q[1],3),str(q[6][0] if q[6] and not isinstance(q[6],str) else q[6])[:170]) for a,q in sorted(B.items(),key=lambda x:-z(x[0])) if not q[0]]
if __name__=='__main__':
    main()
    if not Q: # the strict whole-file comparison counts more functions than the one above: put those back
        import subprocess; A=[x for x in sys.argv[1:] if x!='-v']; subprocess.run([sys.executable,'-W','ignore',t9.R+'/tools/linklib.py',A[0] if A else ','.join(RECIPE)],check=True)
