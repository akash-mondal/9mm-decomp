"""libm.py: the open-source libraries in the program, compiled from their official releases with the compiler of the original and compared byte for byte.
  libm.py scan [LIB]     tries sets of switches, prints how many functions each gives
  libm.py diff LIB NAME  differences of one function with the best switches"""
import sys,os,re,json,glob,subprocess,tempfile,shutil,collections,itertools,pickle
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9
L=t9.R+'/libs'; CC1=os.environ.get("CC1") or m9.G+"/cc1"
FT=L+'/freetype-2.3.7/freetype-2.3.7'; PNG=L+'/libpng-1.2.16/libpng-1.2.16'; Z=L+'/zlib-1.2.3/zlib-1.2.3'; LUA=L+'/lua-5.1.4/lua-5.1.4/src'; LUA3=L+'/lua-5.1.3/lua-5.1.3/src'; MPC=L+'/musepack-r435/musepack_src_r435'; TX=L+'/tinyxml-2.5.3/tinyxml'
FTF='base/ftsystem base/ftinit base/ftdebug base/ftbase base/ftbbox base/ftbdf base/ftbitmap base/ftgasp base/ftglyph base/ftgxval base/ftlcdfil base/ftmm base/ftotval base/ftpfr base/ftstroke base/ftsynth base/fttype1 base/ftwinfnt base/ftpatent base/ftxf86 base/ftcid autofit/autofit bdf/bdf cache/ftcache cff/cff cid/type1cid gzip/ftgzip lzw/ftlzw pcf/pcf pfr/pfr psaux/psaux pshinter/pshinter psnames/psnames raster/raster sfnt/sfnt smooth/smooth truetype/truetype type1/type1 type42/type42 winfonts/winfnt otvalid/otvalid gxvalid/gxvalid'.split()
LIBS={'freetype':([f'{FT}/src/{x}.c' for x in FTF],['-I'+FT+'/include','-DFT2_BUILD_LIBRARY']),
 'libpng':(sorted(glob.glob(PNG+'/png*.c')),['-I'+PNG,'-I'+Z]),'zlib':(sorted(glob.glob(Z+'/*.c')),['-I'+Z]),
 'lua514':(sorted(glob.glob(LUA+'/*.c')),['-I'+LUA]),'lua513':(sorted(glob.glob(LUA3+'/*.c')),['-I'+LUA3]),
 'mpc':([*sorted(glob.glob(MPC+'/libmpcdec/*.c')),MPC+'/common/crc32.c'],['-I'+MPC+'/include','-I'+MPC+'/libmpcdec'])}
BASE=['-quiet','-m32','-mmacosx-version-min=10.7','-w','-D__MACH__','-D__APPLE__','-nostdinc','-isystem',m9.G+'/include','-isystem',t9.R+'/stl/cinclude']
def fixasm(x):
    """what the assembler and linker of the original do differently: test REG,REG has its operands the other way round in the code; calls through stubs go straight to a function of the same program"""
    x=re.sub(r'(\ttest[bwl]\t)(%\w+), (%\w+)$',r'\1\3, \2',x,flags=re.M)
    x=re.sub(r'\.section __IMPORT,__jump_table[^\n]*\n(?:L[^\n]*\$stub"?:\n\t\.indirect_symbol[^\n]*\n\thlt[^\n]*\n)*','',x)
    x=re.sub(r'(\.align \d+),0x90',r'\1,0xd6',x)
    return re.sub(r'"?\bL([^\s"]+?)\$stub"?',r'\1',x)
OP1={'add':0x05,'or':0x0d,'and':0x25,'sub':0x2d,'xor':0x35,'cmp':0x3d}
def fillers(x):
    """puts the three code sections (__text, inline functions, start-up routine) one after another like the linker does, with 0x90 between them, and
    marks the padding inside of them: 0xd6, and 0xd7 for the .align 1 that stands in front of every C++ function and is filled on its own"""
    S={'.text':[],'textcoal':[],'StaticInit':[]}; o=[]; now=o
    for l in x.split('\n'):
        if l.startswith(('\t.text','\t.section','\t.data','\t.cstring','\t.const','\t.literal')):
            k='.text' if l.startswith('\t.text') else next((k for k in ('textcoal','StaticInit') if k in l and '__TEXT' in l),None)
            now=S[k] if k else o
            if k: continue
        m=now is not o and re.match(r'\t\.align (\d+)',l); now.append(f"\t.align {m[1]},{'0xd7' if m[1]=='1' else '0xd6'}" if m else l)
    return '\n'.join(['\t.text',*S['.text'],*(l for k in ('textcoal','StaticInit') if S[k] for l in ['\t.align 4,0x90',*S[k]]),*o])
def eaxform(x):
    """an address as operand of an operation with eax: the assembler of the original takes the form without a register byte"""
    return re.sub(r'^\t(add|or|and|sub|xor|cmp)l\t\$((?:\d+\+)?"?[A-Za-z_][^\s,"]*"?(?:[+-]\d+)?), %eax$',lambda m:f'\t.byte {OP1[m[1]]}\n\t.long {m[2]}',x,flags=re.M)
def shorten(d,x,mc):
    """which jumps are short: decided with the algorithm of the original assembler (all short at first, a jump that does not reach grows and stays
    long, padding is counted again in every pass); llvm-mc decides differently when padding lies between.  The jumps are written out as bytes."""
    import struct; CC={c:i for i,c in enumerate('o no b ae e ne be a s ns p np l ge le g'.split())}; CC.update(c=2,nae=2,nb=3,nc=3,z=4,nz=5,na=6,nbe=7,pe=10,po=11,nge=12,nl=13,ng=14,nle=15)
    X=x.split('\n'); E=[]; Y=[]; F_={}; text=False # elements of the text section: (line, 'j' condition label) or (line, 'a', power)
    for i,l in enumerate(X):
        s=l.strip()
        if s.startswith(('.text','.section','.cstring','.const','.data','.literal','.static_data','.comm','.lcomm','.zerofill')): text=s.startswith('.text') or '__text' in s
        if text:
            m=re.match(r'(jmp|j\w+)\t("?L[^\s,*]*)$',s)
            if m and (m[1]=='jmp' or m[1][1:] in CC): E.append((i,'j',m[1],m[2])); Y.append(f'\t.byte 0,0\nLe9_{len(E)-1}:'); continue
            m=re.match(r'\.align (\d+)',s)
            if m: E.append((i,'a',int(m[1]),s)); Y.append(f'Le9_{len(E)-1}:'); continue
            m=re.match(r'("?L[^:]*):',s)
            if m: F_[m[1]]=len(E) # the label lies in the piece in front of element len(E)
        Y.append(l)
    T=sorted({e[3] for e in E if e[1]=='j'}); E.append((len(X),'a',0,'')); n=len(E); Y.append('\t.text\nLe9_%d:'%(n-1))
    if not T or any(t not in F_ for t in T): return x
    open(d+'/z.s','w').write('\t.text\nLe9_s:\n'+'\n'.join(Y)+'\n\t.data\n'+''.join(f'\t.long Le9_{i}-Le9_s\n' for i in range(n))+''.join(f'\t.long {t}-Le9_s\n' for t in T))
    r=subprocess.run([*mc,d+'/z.s','-o',d+'/z.o'],capture_output=True,text=True)
    if r.returncode: return x
    b=open(d+'/z.o','rb').read(); o=28; V=None
    for _ in range(struct.unpack_from('<I',b,16)[0]):
        c,s=struct.unpack_from('<2I',b,o)
        if c==1:
            for q in range(o+56,o+56+68*struct.unpack_from('<I',b,o+48)[0],68):
                if b[q:q+16].rstrip(b'\0')==b'__data': sz,of=struct.unpack_from('<2I',b,q+36); V=struct.unpack_from(f'<{n+len(T)}I',b,of+sz-4*(n+len(T)))
        o+=s
    P=V[:n]; L=dict(zip(T,V[n:])) # positions with short jumps and without padding; a jump element ends at P
    start=[0,*P[:-1]]; fix=[P[i]-start[i]-(1 if E[i][1]=='j' else 0) for i in range(n)] # fixed part of a piece, then the variable part
    pad=lambda a,p:-a%(1<<p); ad=[]; a=0; big=[False]*n; size=[0]*n
    for i in range(n): ad.append(a); a+=fix[i]; size[i]=1 if E[i][1]=='j' else pad(a,E[i][2]); a+=size[i]
    while True:
        st=0; moved=False
        for i in range(n):
            was=ad[i]; ad[i]+=st
            if E[i][1]=='a': g=pad(ad[i]+fix[i],E[i][2])-pad(was+fix[i],E[i][2])
            elif big[i]: g=0
            else:
                k=F_[E[i][3]]; base=ad[k]+(st if MOVE and k>i else 0); aim=base+L[E[i][3]]-start[k]-ad[i]-fix[i]
                g=0
                if not -127<=aim<=128: big[i]=True; g=3 if E[i][2]=='jmp' else 4
            if g: st+=g; size[i]+=g; moved=True
        if not moved: break
    for i,(l,k,c,t) in enumerate(E):
        if k!='j': continue
        X[l]=(f'\t.byte {0xeb if c=="jmp" else 0x70+CC[c[1:]]}, {t}-.-1' if not big[i] else '\t.byte 0xe9\n\t.long '+t+'-.-4' if c=='jmp' else f'\t.byte 0x0f, {0x80+CC[c[1:]]}\n\t.long {t}-.-4')
    return '\n'.join(X)
MOVE=os.environ.get('MOVE','1')=='1' # a target further on is taken to move like the jump itself
def comp(src,args,start=0,cc=CC1):
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t')
    r=subprocess.run([cc,*BASE,*args,src,'-o',d+'/x.s'],capture_output=True,text=True,timeout=120,env={**os.environ,**({} if start=="" else {"PEEP_START":str(start)})})
    if r.returncode: shutil.rmtree(d); return None,'\n'.join(l for l in r.stderr.splitlines() if 'error' in l)[:400] or r.stderr[-300:]
    x=re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',fixasm(open(d+'/x.s').read())).replace('___stack_chk_fail_local','___stack_chk_fail'); x=fillers(eaxform(x))
    x=shorten(d,x,['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj']); open(d+'/x.s','w').write(x)
    r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',d+'/x.s','-o',d+'/x.o'],capture_output=True,text=True)
    if r.returncode: shutil.rmtree(d); return None,'assembler '+r.stderr[:300]
    open(d+'/y.s','w').write(re.sub(r'(\.align \d+),0xd([67])',lambda m:m[1]+(',0x0e' if m[2]=='6' else ',0x0f'),open(d+'/x.s').read())); subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',d+'/y.s','-o',d+'/x.o2'],check=True)
    pads(d+'/x.o')
    return d,[a or b for a,b in re.findall(r'^(?:"([^"\n]+)"|([^\s":]+)):',x,re.M)]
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
                    sz,of=struct.unpack_from('<2I',b,q+36); T=bytes(b[of:of+sz]); U=open(p+'2','rb').read()[of:of+sz]; D=bytes(1 if u==0xd6 and v==0x0e else 2 if u==0xd7 and v==0x0f else 0 for u,v in zip(T,U))
                    for m in re.finditer(rb'\x01+|\x02',D): # padding: the bytes that change with the filler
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
