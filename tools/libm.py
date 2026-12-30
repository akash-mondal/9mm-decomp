"""libm.py: the open-source libraries in the program, compiled from their official releases with the compiler of the original and compared byte for byte.
  libm.py scan [LIB]     tries sets of switches, prints how many functions each gives
  libm.py diff LIB NAME  differences of one function with the best switches"""
import sys,os,re,json,glob,subprocess,tempfile,shutil,collections,itertools,pickle
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9
L=t9.R+'/libs'; CC1=os.environ.get("CC1") or m9.G+"/cc1"
FT=L+'/freetype-2.3.7/freetype-2.3.7'; PNG=L+'/libpng-1.2.16/libpng-1.2.16'; Z=L+'/zlib-1.2.3/zlib-1.2.3'; LUA=L+'/lua-5.1.4/lua-5.1.4/src'; LUA3=L+'/lua-5.1.3/lua-5.1.3/src'; MPC=L+'/musepack-r475/musepack_src_r475'; TX=L+'/tinyxml-2.5.3/tinyxml'
FTF='base/ftsystem base/ftinit base/ftdebug base/ftbase base/ftbbox base/ftbdf base/ftbitmap base/ftgasp base/ftglyph base/ftgxval base/ftlcdfil base/ftmm base/ftotval base/ftpfr base/ftstroke base/ftsynth base/fttype1 base/ftwinfnt base/ftpatent base/ftxf86 base/ftcid autofit/autofit bdf/bdf cache/ftcache cff/cff cid/type1cid gzip/ftgzip lzw/ftlzw pcf/pcf pfr/pfr psaux/psaux pshinter/pshinter psnames/psnames raster/raster sfnt/sfnt smooth/smooth truetype/truetype type1/type1 type42/type42 winfonts/winfnt otvalid/otvalid gxvalid/gxvalid'.split()
LIBS={'freetype':([f'{FT}/src/{x}.c' for x in FTF],['-I'+FT+'/include','-DFT2_BUILD_LIBRARY']),
 'libpng':(sorted(glob.glob(PNG+'/png*.c')),['-I'+PNG,'-I'+Z]),'zlib':(sorted(glob.glob(Z+'/*.c')),['-I'+Z]),
 'lua514':(sorted(glob.glob(LUA+'/*.c')),['-I'+LUA]),'lua513':(sorted(glob.glob(LUA3+'/*.c')),['-I'+LUA3]),
 'mpc':(sorted(glob.glob(MPC+'/libmpcdec/*.c')),['-I'+MPC+'/include','-I'+MPC+'/libmpcdec'])}
BASE=['-quiet','-m32','-mmacosx-version-min=10.7','-w','-D__MACH__','-D__APPLE__','-nostdinc','-isystem',m9.G+'/include','-isystem',t9.R+'/stl/cinclude']
def fixasm(x):
    """what the assembler and linker of the original do differently: test REG,REG has its operands the other way round in the code; calls through stubs go straight to a function of the same program"""
    x=re.sub(r'(\ttest[bwl]\t)(%\w+), (%\w+)$',r'\1\3, \2',x,flags=re.M)
    x=re.sub(r'\.section __IMPORT,__jump_table[^\n]*\n(?:L[^\n]*\$stub"?:\n\t\.indirect_symbol[^\n]*\n\thlt[^\n]*\n)*','',x)
    x=re.sub(r'(\.align \d+),0x90',r'\1,0xd6',x)
    return re.sub(r'"?\bL([^\s"]+?)\$stub"?',r'\1',x)
def comp(src,args,start=0,cc=CC1):
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t')
    r=subprocess.run([cc,*BASE,*args,src,'-o',d+'/x.s'],capture_output=True,text=True,timeout=120,env={**os.environ,**({} if start=="" else {"PEEP_START":str(start)})})
    if r.returncode: shutil.rmtree(d); return None,'\n'.join(l for l in r.stderr.splitlines() if 'error' in l)[:400] or r.stderr[-300:]
    x=re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',fixasm(open(d+'/x.s').read())).replace('___stack_chk_fail_local','___stack_chk_fail'); open(d+'/x.s','w').write(re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',x))
    r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',d+'/x.s','-o',d+'/x.o'],capture_output=True,text=True)
    if r.returncode: shutil.rmtree(d); return None,'assembler '+r.stderr[:300]
    open(d+'/y.s','w').write(re.sub(r'(\.align \d+),0xd6',r'\1,0x0e',open(d+'/x.s').read())); subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',d+'/y.s','-o',d+'/x.o2'],check=True)
    pads(d+'/x.o')
    return d,re.findall(r'^"?([^\s":]+)"?:',x,re.M)
NOP={1:'90',2:'6690',3:'0f1f00',4:'0f1f4000',5:'0f1f440000',6:'660f1f440000',7:'0f1f8000000000',8:'0f1f840000000000'}
for i in range(9,16): NOP[i]={9:'660f1f840000000000',10:'662e0f1f840000000000'}.get(i) or NOP[(i)//2]+NOP[i-i//2]
def pads(p):
    """the assembler of the original fills gaps with long no-operations (the table of the GNU assembler)"""
    b=bytearray(open(p,'rb').read()); o=28
    import struct
    for _ in range(struct.unpack_from('<I',b,16)[0]):
        c,n=struct.unpack_from('<2I',b,o)
        if c==1:
            for k in range(struct.unpack_from('<I',b,o+48)[0]):
                q=o+56+68*k
                if b[q:q+6]==b'__text':
                    sz,of=struct.unpack_from('<2I',b,q+36); T=bytes(b[of:of+sz]); U=open(p+'2','rb').read()[of:of+sz]; D=bytes(1 if u==0xd6 and v==0x0e else 0 for u,v in zip(T,U))
                    for m in re.finditer(rb'\x01+',D): # padding: the bytes that change with the filler
                        k=len(m[0]); b[of+m.start():of+m.end()]=bytes.fromhex(NOP[k]) if k<16 else b'\x90'*k
        o+=n
    open(p,'wb').write(b)
def one(x):
    lib,src,args,want=x; I=t9.info(); d,N=comp(src,args)
    if d is None: return x,{},N
    o={}
    for n in N:
        if n in I['N2A']:
            a=I['N2A'][n]
            if want and a not in want: continue
            try: r=m9.compare(a,I['NEXT'][a]-a,t9.link(d+'/x.o',n)); o[a]=r[:2] if not want else r
            except Exception as e: o[a]=(False,-1.0)
    shutil.rmtree(d); return x,o,None
SW=[('-O2','-Os','-O3'),(('-mdynamic-no-pic',),()),(('-mtune=core2',),('-mtune=generic',),()),((),('-fno-strict-aliasing',)),(('-msse3',),)]
def main():
    names=[n for n in LIBS if len(sys.argv)<3 or n in sys.argv[2].split(',')]; J=[]
    for n in names:
        S,A=LIBS[n]
        for sw in itertools.product(*SW):
            f=[]; [f.extend([y] if isinstance(y,str) else y) for y in sw]
            for s in S:
                if len(sys.argv)<4 or os.path.basename(s)[:-2] in sys.argv[3].split(','): J.append((n,s,[*A,*f],None))
    T=collections.defaultdict(dict); E={}
    with Pool(16) as p:
        for x,o,e in p.imap_unordered(one,J,chunksize=4):
            k=(x[0],' '.join(x[2][len(LIBS[x[0]][1]):])); T[k].update(o)
            if e: E[x[0],os.path.basename(x[1])]=e
    I=t9.info(); z=lambda a:I['NEXT'][a]-a
    for n in names:
        R=sorted(((sum(z(a) for a,r in o.items() if r[0]),sum(r[0] for r in o.values()),len(o),sum(map(z,o)),k[1]) for k,o in T.items() if k[0]==n),reverse=True); print('==',n); [print('  ',*r) for r in R[:4]]; [print('   error',f,e[:200]) for (l,f),e in E.items() if l==n][:6]
    pickle.dump(dict(T),open('/dev/shm/9mm/libm.pkl','wb'))
if __name__=='__main__': main()
