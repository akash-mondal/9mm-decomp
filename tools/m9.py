"""m9: compiles a source file with the compiler of the original (Apple GCC 4.2.1, -Os -mtune=core2) and compares every function byte for byte.
Addresses of calls and data are compared by what they point to. Used by nine check/submit/audit and by bytematch.py."""
import json,multiprocessing
import os,re,sys,struct,subprocess,tempfile,shutil,difflib
import t9,capstone
R=t9.R; G=R+'/gcc42/b/gcc'; D='/dev/shm/9mm/g42'; B=0x10000000; X86=capstone.x86
PRE='''#ifndef PRE42
#define PRE42
#define nullptr __null
#define override
#define final
#define noexcept throw()
#define constexpr const
#define alignas(x) __attribute__((aligned(x)))
#define char16_t unsigned short
#define char32_t unsigned int
#define optnone
#define SA_(a,b) a##b
#define SA2_(a,b) SA_(a,b)
#define static_assert(...) extern int SA2_(sa_,__LINE__)
#define __builtin_unreachable() __builtin_trap()
#endif
'''
FL=['-Os','-m32','-mdynamic-no-pic','-mmacosx-version-min=10.7','-msse3','-mtune=core2','-fno-strict-aliasing','-w','-fpermissive','-fno-rtti','-D_GLIBCXX_EXTERN_TEMPLATE=1','-D__MACH__','-D__APPLE__']
def conv(s):
    """the few newer C++ spellings in our older files, in C++98"""
    s=re.sub(r'static_assert\s*\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\)\s*;','',s)
    s=re.sub(r'\)(\s*(?:const)?\s*(?:noexcept)?)\s*=\s*default\s*;',r')\1 {}',s); s=re.sub(r'=\s*delete\s*;',';',s)
    s=re.sub(r'template\s*<\s*int\s*=\s*0\s*>\s*(?=inline)','',s); s=re.sub(r'\[\[[^\]]*\]\]','',s)
    s=re.sub(r'__attribute__\(\((?:noinline|optnone|always_inline|musttail)(?:,\s*(?:noinline|optnone|always_inline))*\)\)','',s)
    V=r'((?:const )?(?:::)?(?:glitch::)?(?:core::)?(?:vector[23]d\w*(?:<\w+>)?|position2d\w*(?:<\w+>)?|dimension2d\w*(?:<\w+>)?|rect[if]?(?:<\w+>)?|quaternion|line[23]df?(?:<\w+>)?|triangle3df?(?:<\w+>)?|aabbox3d\w*(?:<\w+>)?))'
    s=re.sub(r'\b'+V+r'(\s+\w+)\s*=?\s*\{\s*\}\s*;',lambda m:f'{m[1]}{m[2]} = {m[1].replace("const ","")}();',s)
    s=re.sub(r'\b'+V+r'(\s+\w+)\s*=?\s*\{([^{};]+)\}\s*;',r'\1\2(\3);',s); s=re.sub(r'\b'+V+r'\{([^{};]*)\}',r'\1(\2)',s)
    s=re.sub(r'\benum\s+(class\s+|struct\s+)?(\w+)\s*:\s*[\w ]+(?=[{;])',r'enum \2 ',s)
    s=re.sub(r'^(\s*(?:template\s*<.*>)?\s*)using\s+(\w+)\s*=\s*([^;]+);',r'\1typedef \3 \2;',s,flags=re.M)
    s=re.sub(r'template\s*<([^<>;{}()]*=[^<>;{}()]*)>(?=\s*(?!class|struct|union)[\w:<>&*, ]+\([^;{}]*\)\s*(?:const)?\s*[;{])',lambda m:'template <'+re.sub(r'\s*=\s*[^,]+','',m[1])+'>',s)
    return s
def put(p,s):
    os.makedirs(os.path.dirname(p),exist_ok=True); q=f'{p}.{os.getpid()}'; open(q,'w').write(s); os.rename(q,p)
def tree(inc):
    """converted copy of a header folder, only what changed"""
    o=D+'/i'+str(abs(hash_(inc))); put_=False
    if not os.path.exists(D+'/pre.h') or open(D+'/pre.h').read()!=PRE: put(D+'/pre.h',PRE)
    for r,_,F in os.walk(inc,followlinks=True):
        for f in F:
            if not f.endswith('.h'): continue
            p=os.path.join(r,f); q=o+'/'+os.path.relpath(p,inc)
            try:
                a=os.stat(p).st_mtime_ns
                if not os.path.exists(q) or os.stat(q).st_mtime_ns!=a: put(q,conv(open(p,errors='replace').read())); os.utime(q,ns=(a,a))
            except FileNotFoundError: pass
    return o
def hash_(s):
    import zlib; return zlib.crc32(s.encode())
_I=[]
def segs():
    d=open(t9.R+'/game/9mm','rb').read(); o=28; S=[]
    if d[:4]==b'\xca\xfe\xba\xbe':
        for i in range(struct.unpack_from('>I',d,4)[0]):
            c,_,of,sz,_=struct.unpack_from('>5I',d,8+20*i)
            if c==7: d=d[of:of+sz]
    for _ in range(struct.unpack_from('<I',d,16)[0]):
        c,s=struct.unpack_from('<2I',d,o)
        if c==1: va,vs,fo,fs=struct.unpack_from('<4I',d,o+24); _I.append([va,vs,bytearray(d[fo:fo+fs])])
        if c==1: S+=[struct.unpack_from('<9I',d,o+88+68*k) for k in range(struct.unpack_from('<I',d,o+48)[0])]
        if c==2: sy=struct.unpack_from('<4I',d,o+8)
        if c==11: ind=struct.unpack_from('<I',d,o+56)[0]
        o+=s
    # pointers to imported data (the empty string, streams, ...) are filled by the system: put in the addresses that t9.link gives to these names
    for x in S:
        if x[6]&0xff!=6: continue
        for k in range(x[1]//4):
            ix=struct.unpack_from('<I',d,ind+4*(x[7]+k))[0]; at=x[0]+4*k
            if ix>=0x40000000 or image(at,4)!=bytes(4): continue
            q=sy[2]+struct.unpack_from('<I',d,sy[0]+12*ix)[0]; v=t9.resolve(d[q:d.index(b'\0',q)].decode())
            for g in _I:
                if v and g[0]<=at<g[0]+g[1]: struct.pack_into('<I',g[2],at-g[0],v)
def image(a,n):
    if not _I: segs()
    for va,vs,b in _I:
        if va<=a<va+vs: return bytes(b[a-va:a-va+n]+bytes(n))[:n]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def text_table(c,base):
    """position independent switch: (start, end) of the jump table that stands in the code behind its jmp, or None; c = code of one function"""
    L=[]; pb=0
    for i in md.disasm(c,base):
        L.append(i)
        if i.mnemonic=='pop' and len(L)>1 and L[-2].bytes==b'\xe8\0\0\0\0': pb=i.address
        if i.mnemonic=='jmp' and i.operands[0].type==X86.X86_OP_REG and pb:
            m=next((k for x in L[-4:] for k in x.operands if k.type==X86.X86_OP_MEM and k.mem.scale==4 and k.mem.base),None); q=next((x for x in L[:-12:-1] if x.mnemonic=='cmp' and x.operands[1].type==X86.X86_OP_IMM),None)
            if m and q:
                t=(pb+m.mem.disp-base)&0xffffffff; n=4*(q.operands[1].imm+1)
                if i.address+len(i.bytes)-base<=t<=i.address+len(i.bytes)-base+3 and t+n<len(c): return t,t+n
            return None
def compare(a,z,bl):
    """-> identical?, share of equal instructions, [(kind, original, ours)] around the differences"""
    e=struct.unpack_from('<I',bl)[0]; m=bl[16:]; o=e-B; w=image(a,z); tables=True
    if b'\xe8\0\0\0\0' in w[:40]:
        T=text_table(w,a); U=text_table(m[o:o+z*2+4096],e) if T else None
        if T:
            tables=T==U and w[T[0]:T[1]]==m[o+U[0]:o+U[1]] # the entries count from the same place in both
            if T: w=w[:T[0]]+b'\x90'*(T[1]-T[0])+w[T[1]:]
            if U: m=m[:o+U[0]]+b'\x90'*(U[1]-U[0])+m[o+U[1]:]
    X=list(md.disasm(w,a))
    # Most comparisons need only a prefix. Keep the entire PIC search window
    # and fall back whenever the end of a mismatch could have been truncated.
    limit = min(len(m), o+z+4096)
    stop = limit if b'\xe8\0\0\0\0' in w else min(limit, o+z+32)
    Y=list(md.disasm(m[o:stop],e))
    while len(X)>1 and X[-1].mnemonic=='nop' : X.pop()
    n=X[-1].address+len(X[-1].bytes)-a
    def pointers(ao,q):
        """a table of texts (static const char* const names[]): the linker chose the addresses, so every text it points to is compared, to the end of our table"""
        k=0
        while k<1000 and q+4*k+4<=len(m):
            c=struct.unpack_from('<I',m,q+4*k)[0]-B; w_=image(ao+4*k,4)
            if not 0<c<len(m): break
            o=struct.unpack('<I',w_)[0] if w_ and len(w_)==4 else 0; x=m.find(b'\0',c)
            if not 0x44e000<=o<0x514000 or x<0 or bytes(m[c:x+1])!=bytes(image(o,x+1-c) or b''): return False
            k+=1
        return k>0
    def data(ao,ac,i,imm=False):
        if not B<=ac<B+len(m): return False
        q=ac-B; M=[k.size for k in i.operands if k.type==X86.X86_OP_MEM]
        if i.mnemonic.startswith('jmp'):
            for k in range(2000):
                C=struct.unpack_from('<I',m+bytes(8),q+4*k)[0]-e if q+4*k<len(m) else -1
                if not 0<=C<n: return k>0
                if struct.unpack('<I',image(ao+4*k,4) or bytes(4))[0]-a!=C: return False
            return True
        if M and not imm and i.mnemonic!='lea': return image(ao,max(M))==m[q:q+max(M)] or max(M)==4 and pointers(ao,q)
        x=m.find(b'\0',q); t=m[q:x+1]; return image(ao,len(t))==t or pointers(ao,q)
    def pic(L): # address in the register of position independent code: call next; next: pop REG
        return next((v.address for u,v in zip(L,L[1:]) if u.bytes==b'\xe8\0\0\0\0' and v.mnemonic=='pop'),0)
    px=pic(X); py=pic(Y)
    def same(x,y,place=True):
        b,c=bytes(x.bytes),bytes(y.bytes)
        if place and x.address-a!=y.address-e or len(b)!=len(c): return False
        if b[0] in(0xe8,0xe9) or b[0]==0x0f and b[1]&0xf0==0x80:
            t=(x.address+len(b)+struct.unpack('<i',b[-4:])[0])&0xffffffff; u=(y.address+len(c)+struct.unpack('<i',c[-4:])[0])&0xffffffff
            return b[:-4]==c[:-4] and (t==u or 0<=t-a<n and (not place or t-a==u-e) and 0<=u-e<n+4096 or u==t9.SELF and t==a or u in(t9.SELF,e) and t9.info()['stubs'].get(t) in t9.info()['F'].get(a,()))
        if b==c: return True
        if not place and len(b)==2 and (b[0]&0xf0==0x70 or b[0]==0xeb): return b[0]==c[0]
        if px and py and x.disp_size==4 and any(k.type==X86.X86_OP_MEM and k.mem.base for k in x.operands):
            f=x.disp_offset; ao,ac=[(p+struct.unpack_from('<I',v,f)[0])&0xffffffff for p,v in((px,b),(py,c))]
            if b[:f]==c[:f] and b[f+4:]==c[f+4:] and (ao==ac or data(ao,ac,x)): return True
        for f in {x.disp_offset if x.disp_size==4 else 0,x.imm_offset if x.imm_size==4 else 0}-{0}:
            if b[:f]==c[:f] and b[f+4:]==c[f+4:] and data(struct.unpack_from('<I',b,f)[0],struct.unpack_from('<I',c,f)[0],x,f==x.imm_offset and x.imm_size==4): return True
        return False
    if tables and len(Y)>=len(X) and all(same(x,y) for x,y in zip(X,Y)): return True,1.0,[]
    while True:
        # end of our function: the first ret/jmp that no earlier branch jumps over
        far=0; k=0
        for k,y in enumerate(Y):
            if y.mnemonic[0]=='j' and y.operands and y.operands[0].type==X86.X86_OP_IMM:
                t=y.operands[0].imm-e
                if 0<=t<n*3+400: far=max(far,t)
            if (y.mnemonic in('ret','jmp') and not (y.mnemonic=='jmp' and k+1<len(Y) and Y[k+1].mnemonic=='nop' and len(y.bytes)==2 and y.operands[0].type==X86.X86_OP_REG) or y.mnemonic=='ud2') and y.address+len(y.bytes)-e>far: break
        if stop == limit or k+1 < len(Y): break
        stop = limit
        Y=list(md.disasm(m[o:limit],e))
    Y=Y[:k+1]
    def key(i,base):
        s=i.mnemonic
        if s[0]=='j' or s=='call': return s
        t=i.op_str
        if px and py and i.disp_size==4 and any(k.type==X86.X86_OP_MEM and k.mem.base not in(0,X86.X86_REG_EBP,X86.X86_REG_ESP) for k in i.operands): t=re.sub(r'([+-]) 0x[0-9a-f]+\]','+ ADDR]',t) # a short distance is an address too
        return s+' '+re.sub(r'0x[0-9a-f]{6,}','ADDR',t)
    q=difflib.SequenceMatcher(None,[key(x,a) for x in X],[key(y,e) for y in Y],autojunk=False); eq=0; out=[]
    def value(x,y):
        """a constant with another value: show both"""
        try:
            if x.mnemonic==y.mnemonic=='jmp' and x.operands[0].type==y.operands[0].type==X86.X86_OP_MEM and x.operands[0].mem.scale==y.operands[0].mem.scale==4: # message only: where the cases of a switch go
                u=[struct.unpack('<I',image((x.disp&0xffffffff)+4*k,4) or bytes(4))[0]-a for k in range(400)]; q=(y.disp&0xffffffff)-B; v=[struct.unpack_from('<I',m+bytes(4),q+4*k)[0]-e if 0<=q+4*k<len(m) else -1 for k in range(400)]
                c=next((k for k in range(400) if not 0<=v[k]<n),400); w_=[k for k in range(c) if u[k]!=v[k]]
                return ' {the switch sends cases to other places: '+', '.join(f'case {k} original +{u[k]:x} yours +{v[k]:x}' for k in w_[:12])+' (case numbers count from the lowest case; check the case labels)}' if w_ else ''
            if x.imm_size==4 and y.imm_size==4 and x.mnemonic==y.mnemonic: # the address of a text
                ao=struct.unpack_from('<I',bytes(x.bytes),x.imm_offset)[0]; ac=struct.unpack_from('<I',bytes(y.bytes),y.imm_offset)[0]
                if 0x44e000<=ao<0x514000 and B<=ac<B+len(m):
                    p=image(ao,300).split(b'\0')[0]; q=bytes(m[ac-B:ac-B+300]).split(b'\0')[0]; ok=lambda b:all(31<c<127 or c in(9,10,13) for c in b)
                    if p!=q and len(p)>1 and ok(p) and ok(q): return f' {{original {json.dumps(p.decode())[:160]}, yours {json.dumps(q.decode())[:160]}}}'
            k,l=[next((k for k in i.operands if k.type==X86.X86_OP_MEM),None) for i in(x,y)]
            if not k or not l or not B<=y.disp&0xffffffff<B+len(m) or k.mem.index or l.mem.index or k.mem.base or l.mem.base: return ''
            z=k.size; p=image(x.disp&0xffffffff,z); q=bytes(m[(y.disp&0xffffffff)-B:][:z])
            if p==q or len(q)<z or not any(p) and not any(q): return ''
            f=(lambda b:repr(struct.unpack('<d',b)[0])) if z==8 and x.mnemonic[-1]=='d' or z==8 and x.mnemonic[0]=='f' else (lambda b:f"{struct.unpack('<f',b)[0]:.9g}") if z==4 and (x.mnemonic.endswith('ss') or x.mnemonic[0]=='f' or 'ss2' in x.mnemonic) else (lambda b:b.hex())
            return f' {{original {f(p)}, yours {f(q)}}}'
        except Exception: return ''
    def fx(i,b):
        s=f'{i.mnemonic} {i.op_str}'
        if (i.mnemonic[0]=='j' or i.mnemonic=='call') and i.operands and i.operands[0].type==X86.X86_OP_IMM:
            t=i.operands[0].imm; s=f'{i.mnemonic} +{t-b:x}' if 0<=t-b<max(n*2,64) else f'{i.mnemonic} {t:x}'
        return f'+{i.address-b:x} {s}'
    for tag,i,j,k,l in q.get_opcodes():
        if tag=='equal':
            for x,y in zip(X[i:j],Y[k:l]):
                if same(x,y,False): eq+=1
                else: out.append(('other target',[fx(x,a)],[fx(y,e)+value(x,y)]))
        else: out.append((tag,[fx(x,a) for x in X[i:j]],[fx(y,e) for y in Y[k:l]]))
    if not out: out.append(('position',[f'{len(X)} instructions, {n} bytes'],[f'{len(Y)} instructions; same instructions, but another encoding, jump target or placement']))
    return False,min(.999,2*eq/max(1,len(X)+len(Y))),out
class GccError(Exception): pass
CC=os.environ.get('M9CC') or os.path.expanduser('~/9mm-private/gcc42/p/cc1plus') # tuned, same output as gcc42/b; patched: PEEP_START sets the state of the scratch register search at the start of every function (TESTER_ISSUES 15)
def tables_in_text(s):
    """position independent code: the original compiler had HAVE_AS_GOTOFF_IN_DATA 0, so the jump tables stand in the code behind their jmp; ours writes them to .const"""
    if '@GOTOFF' not in s: return s
    def one(m):
        q=re.findall(r'"L\d+\$pb"',s[max(0,m.start()-400):m.start()])
        return m[0] if not q else '\t.align 2,0x90\n'+m[1]+':\n'+re.sub(r'(L\d+)@GOTOFF',lambda x:x[1]+'-'+q[-1],m[2])
    x=re.sub(r'\t\.const\n\t\.align 2\n(L\d+):\n((?:\t\.long\tL\d+@GOTOFF\n)+)',one,s)
    # the table is aligned by 4, functions only by 2: let such a function start as in the original
    N=t9.info()['N2A']; out=[]
    for p in re.split(r'(?m)^(?=_\w+:$)',x):
        n=p.split(':',1)[0]
        if n in N and re.search(r'\.align 2,0x90\nL\d+:\n\t\.long',p): out.append('\t.align 2,0x90\n'+('\t.byte 0x90,0x90\n' if N[n]%4==2 else ''))
        out.append(p)
    return ''.join(out)
def compile_(path,inc,extra=(),start=None):
    """-> work folder with x.o; the caller removes it"""
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); src=str(path); i=tree(inc); fl=FL
    if start is not None and start>=100: start-=100; fl=[x for x in FL if x!='-msse3']
    try:
        t=open(src,errors='replace').read(); open(d+'/x.cpp','w').write(f'#line 1 "{os.path.basename(src)}"\n'+conv(t))
        I=['-nostdinc','-isystem',G+'/include','-isystem',R+'/stl/include','-isystem',R+'/stl/include/i386-apple-darwin11','-isystem',R+'/stl/cinclude','-isystem',R+'/libs/boost-1.40.0/boost_1_40_0','-I'+i,'-I'+os.path.dirname(os.path.abspath(src))]
        r=subprocess.run([CC,'-quiet',*fl,*extra,*I,'-include',D+'/pre.h',d+'/x.cpp','-o',d+'/x.s'],capture_output=True,text=True,timeout=120,cwd=d,env=dict(os.environ,PEEP_START=str(start)) if start is not None else None)
        if r.returncode: raise GccError('\n'.join(l.replace(i+'/','').replace(d+'/','') for l in r.stderr.splitlines() if 'error' in l)[:2500] or r.stderr[-800:])
        s=open(d+'/x.s').read().replace('___stack_chk_fail_local','___stack_chk_fail'); s=re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',s)); open(d+'/x.s','w').write(t9.as_apple(tables_in_text(s)))
        r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj','--no-warn',d+'/x.s','-o',d+'/x.o'],capture_output=True,text=True,timeout=60)
        if r.returncode: raise GccError('assembler: '+r.stderr[:600])
        return d
    except BaseException: shutil.rmtree(d,ignore_errors=True); raise
def options(a):
    """the parts of the program were built with different options, see TESTER_ISSUES 17, 20 and 21"""
    if os.environ.get('NOPT'): return ()
    if a<0x1cceba: return ('-fno-regmove',)                             # game
    if 0x1fbe16<=a<0x2193f0: return ()                                  # slim, GLXPlayer: see also pic_options
    return ('-fno-exceptions','-fvisibility=hidden')                    # vox, glitch, gameswf: no exception tables; 298 of 305 vtables are private symbols
def pic_options(a): # apart from options(), because fast.py has a header image only for the sets that options() returns
    return ('-mno-dynamic-no-pic','-fPIC') if 0x1fbe16<=a<0x2193f0 and not os.environ.get('NOPT') else ()
def defined(path,inc,extra=()):
    d=compile_(path,inc,extra); I=t9.info()
    try: return sorted({I['N2A'][n] for n in re.findall(r'^"?([^\s":]+)"?:',open(d+'/x.s').read(),re.M) if n in I['N2A']})
    finally: shutil.rmtree(d,ignore_errors=True)
def names(d): I=t9.info(); return sorted({I['N2A'][n] for n in re.findall(r'^"?([^\s":]+)"?:',open(d+'/x.s').read(),re.M) if n in I['N2A']})
def compared(d,A):
    I=t9.info(); o={}
    for a in A:
        w=''
        for n in I['F'][a]:
            try: o[a]=compare(a,I['NEXT'][a]-a,t9.link(d+'/x.o',n,a)); break
            except Exception as e: w=str(e)[:400]
        else: o[a]=(False,0.0,w)
    return o
MEM=None # quick.py when nine.py runs (or M9CACHE=1): remembers the best start state of code that was seen before
def match1(path,inc,A,extra=(),start=None,fix=None,mid=None):  # A None: every original function the file defines
    """{address: (identical, score, differences or text)} for the functions A of a file"""
    I=t9.info(); o={}
    if A is None: A=defined(path,inc,extra)
    if A: # every function with the options of its own place in the program: a file of the engine also defines weak copies that the linker took from a game file, and the reverse
        G={fix:list(A)} if fix is not None else {}
        for a in sorted(A) if fix is None else (): G.setdefault((*options(a),*pic_options(a)),[]).append(a)
        if mid is not None and fix is None: G.setdefault((*options(mid),*pic_options(mid)),[]) # A is a selection: the main part is that of the whole file
        if len(G)>1:
            y=sorted(A)[len(A)//2] if mid is None else mid; y=(*options(y),*pic_options(y)) # with the options of the main part every function is compared too: some copies come from a library with other options
            J=[(start,path,inc,B,extra,k) for k,B in G.items() if k!=y]+[(start,path,inc,sorted(A),extra,y)]
            if multiprocessing.current_process().name=='MainProcess' and not os.environ.get('SERIAL'):
                with multiprocessing.get_context('fork').Pool(len(J)) as p: R=p.map(_m2,J,1)
            else: R=[_m2(j) for j in J]
            for m in R:
                for a,r in m.items():
                    if a not in o or (r[0],r[1])>(o[a][0],o[a][1]): o[a]=r
            return o
        extra=(*extra,*next(iter(G)))
    try: d=compile_(path,inc,extra,start)
    except GccError as e:
        if A is None: raise
        return {a:(False,0.0,'does not compile with GCC 4.2: '+str(e)) for a in A}
    except subprocess.TimeoutExpired:
        if A is None: raise GccError('took too long')
        return {a:(False,0.0,'GCC 4.2 took too long') for a in A}
    try:
        if A is None: A=names(d)
        o=compared(d,A)
    finally: shutil.rmtree(d,ignore_errors=True)
    return o
def text(r,mx=14):
    """differences for a reader"""
    same,s,w=r[:3]
    if same: return 'BYTES IDENTICAL'
    if isinstance(w,str): return 'BYTES: '+w
    o=[f'BYTES {100*s:.0f} % the same, {len(w)} differences (original | yours):']; k=0
    for tag,x,y in w:
        if k>=mx: o.append(f'       ... {len(w)} in all'); break
        for i in range(max(len(x),len(y))):
            if k>=mx: break
            o.append(f"       {(x[i] if i<len(x) else '-'):46.46} | {y[i] if i<len(y) else '-'}"); k+=1
    return '\n'.join(o)
def loose(v): # without addresses: only used to decide whether another start state is worth a try
    return re.sub(r"0x[0-9a-f]{6,}|\+[0-9a-f]+$|(?<=^call ).*","A",v.split(' {original ')[0])
# start + 100: the same without -msse3. No instruction of the program needs SSE3, but the switch adds some 30 built-in functions, which shifts the running
# numbers of all declarations, and GCC orders some tables by those: some functions fit only with it, others only without
FLIP=100
STARTS=(0,1,2,3,13,14,15,49,50,51,52) # places in reg_alloc_order (i386.c, x86_order_regs_for_local_alloc): eax edx ecx, r8-r15 (not in 32 bit), ebx 12, esi 13, edi 14, SSE, x87, MMX, and the unused last five (48-52) are eax again
CCA=os.environ.get('M9CC') or os.path.expanduser('~/9mm-private/gcc42/p/cc1plus') # the tuned compiler: the same output, and with PEEP_ALL all start states in one run
def _text(s):
    s=s.replace('___stack_chk_fail_local','___stack_chk_fail'); return t9.as_apple(tables_in_text(re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',s))))
def _asm(s,o):
    open(o[:-1]+'s','w',errors='surrogateescape').write(s); r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj','--no-warn',o[:-1]+'s','-o',o],capture_output=True,text=True,timeout=60)
    if r.returncode: raise GccError('assembler: '+r.stderr[:600])
def compile_all(path,inc,extra=(),flip=False):
    """one compiler run for all start states -> folder with x.o (start 0), raw text, {function: (from, to, [(start, text)])} for those where other starts give other code"""
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); src=str(path); i=tree(inc); fl=[x for x in FL if x!='-msse3'] if flip else FL
    try:
        open(d+'/x.cpp','w').write(f'#line 1 "{os.path.basename(src)}"\n'+conv(open(src,errors='replace').read()))
        I=['-nostdinc','-isystem',G+'/include','-isystem',R+'/stl/include','-isystem',R+'/stl/include/i386-apple-darwin11','-isystem',R+'/stl/cinclude','-isystem',R+'/libs/boost-1.40.0/boost_1_40_0','-I'+i,'-I'+os.path.dirname(os.path.abspath(src))]
        r=subprocess.run([CCA,'-quiet',*fl,*extra,*I,'-include',D+'/pre.h',d+'/x.cpp','-o',d+'/x.s'],capture_output=True,text=True,timeout=120,cwd=d,env=dict(os.environ,PEEP_START='0',PEEP_ALL=','.join(map(str,STARTS[1:]))))
        if r.returncode: raise GccError('\n'.join(l.replace(i+'/','').replace(d+'/','') for l in r.stderr.splitlines() if 'error' in l)[:2500] or r.stderr[-800:])
        raw=open(d+'/x.s','rb').read(); V={}
        for l in open(d+'/x.pidx') if os.path.exists(d+'/x.pidx') else ():
            k,a,b,n=l.split(None,3); a=int(a); b=int(b); seen={raw[a:b]}; u=[]
            for st in STARTS[1:]:
                if not os.path.exists(f'{d}/x.p{k}.{st}'): continue # the same as an earlier state
                x=open(f'{d}/x.p{k}.{st}','rb').read()
                if x not in seen: seen.add(x); u.append((st,x))
            if u: n=n.strip(); V[n[1:] if n[0]=='*' else '_'+n]=(a,b,u)
        _asm(_text(raw.decode(errors='surrogateescape')),d+'/x.o'); return d,raw,V
    except BaseException: shutil.rmtree(d,ignore_errors=True); raise
PAR=1 # mm.py sets it when only a few files are checked: copies of this process that compare at the same time
def side(fn,L):
    """[fn(x) for x in L], up to PAR at a time in copies of this process"""
    if PAR<2 or len(L)<2: return [fn(x) for x in L]
    import pickle,signal; o=[None]*len(L); run={}; i=0; left=list(range(len(L)))
    def start(i):
        a,b=os.pipe(); p=os.fork()
        if p==0:
            try: os.close(a); f=os.fdopen(b,'wb'); pickle.dump((1,fn(L[i])),f); f.close()
            except BaseException as e:
                try: pickle.dump((0,repr(e)[:400]),f); f.close()
                except BaseException: pass
            finally: os._exit(0)
        os.close(b); run[i]=(p,os.fdopen(a,'rb'))
    while left or run:
        while left and len(run)<PAR: start(left.pop(0))
        k=next(iter(run)); p,f=run.pop(k); x=f.read(); f.close(); os.waitpid(p,0); ok,v=pickle.loads(x) if x else (0,'a comparing copy died')
        if not ok: raise RuntimeError(v)
        o[k]=v
    return o
def compared_par(d,B):
    if PAR<2 or len(B)<4: return compared(d,B)
    I=t9.info(); z=sorted(B,key=lambda a:a-I['NEXT'][a]); n=min(PAR,len(B)); G=[z[i::n] for i in range(n)]; o={}
    for x in side(lambda g:compared(d,g),G): o.update(x)
    return o
def matchall(path,inc,A,extra=(),flip=False,mid=None,names_=None,least=0.):
    """{address: (identical, score, differences, best start)} over all start states with one compiler run per set of options. A None: names_(names in the file) chooses"""
    I=t9.info(); o={}; f0=FLIP if flip else 0; C={}; op=lambda a:(*options(a),*pic_options(a))
    try:
        y=op(mid) if mid is not None else None
        if A is None: C[y]=compile_all(path,inc,(*extra,*y),flip); A=names_(names(C[y][0]))
        if not A: return {}
        A=sorted(A); y=y if y is not None else op(A[len(A)//2]); Q={}
        for a in A: Q.setdefault(op(a),[]).append(a)
        for k in [*(k for k in Q if k!=y),y]:
            B=[a for a in (A if k==y else Q[k]) if a not in o or not o[a][0]]; d=None
            if not B: continue
            try:
                if k not in C: C[k]=compile_all(path,inc,(*extra,*k),flip)
                d,raw,V=C[k]
            except GccError as e: m={a:(False,0.0,'does not compile with GCC 4.2: '+str(e),f0) for a in B}
            except subprocess.TimeoutExpired: m={a:(False,0.0,'GCC 4.2 took too long',f0) for a in B}
            if d:
                m={a:(*r[:3],f0) for a,r in compared_par(d,B).items()}
                W={a:next((n for n in I['F'][a] if n in V),None) for a,r in m.items() if not r[0] and not isinstance(r[2],str) and r[1]>=least}; W={a:n for a,n in W.items() if n}
                def turn(r):
                    w=[a for a,n in W.items() if r<len(V[n][2])]; L=sorted({V[W[a]][:2]+(W[a],) for a in w}); s=[]; p=0
                    for a,b,n in L: s+=[raw[p:a],V[n][2][r][1]]; p=b
                    e=d+'/r%d'%r; os.mkdir(e); _asm(_text(b''.join([*s,raw[p:]]).decode(errors='surrogateescape')),e+'/x.o'); return r,compared(e,w)
                N=range(max((len(V[n][2]) for n in W.values()),default=0))
                for r in [N] if PAR>1 and N else [[x] for x in N]:
                    for r,q in side(turn,list(r)):
                        for a,v in q.items():
                            if (bool(v[0]),v[1])>(bool(m[a][0]),m[a][1]): m[a]=(*v[:3],V[W[a]][2][r][0]+f0)
                    W={a:n for a,n in W.items() if not m[a][0]}
            for a,v in m.items():
                if a not in o or (bool(v[0]),v[1])>(bool(o[a][0]),o[a][1]): o[a]=v
        return o
    finally:
        for c in C.values(): shutil.rmtree(c[0],ignore_errors=True)
def _m2(x): return match1(*x[1:5],x[0],x[5])
def _m1(x): return x[0],match1(*x[1:5],x[0],None,x[5])
def match(path,inc,A,extra=(),starts=STARTS,keep=None,guess=None):
    """the best result over the possible states of the scratch register search at the start of the function"""
    mid=None; o=None
    if A is None and guess is not None: # one compiler run for the names and the comparison, if the whole file was built with the options `guess`
        d=compile_(path,inc,(*extra,*guess),starts[0])
        try:
            A=names(d)
            if A: mid=A[len(A)//2]
            if keep: A=[a for a in A if keep(a)]
            if A and all((*options(a),*pic_options(a))==tuple(guess) for a in A+[mid]): o=compared(d,A)
        finally: shutil.rmtree(d,ignore_errors=True)
    elif A is None:
        A=defined(path,inc,extra)
        if keep and A: mid=A[len(A)//2]; A=[a for a in A if keep(a)] # the headers bring hundreds of functions along that nobody asked for
    if not A: return {}
    if o is None: o=match1(path,inc,A,extra,starts[0],None,mid)
    o={a:r+(starts[0],) for a,r in o.items()}
    g=lambda x:re.sub(r'\b(e?[abcd]x|[abcd]l|e?[sd]i)\b','R',re.sub(r'^\S+ ','',x))
    # another start can only help where the same instruction uses another register
    pick=lambda:[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and (any(len(x)==len(y) and [g(v) for v in x]==[g(v) for v in y] for _,x,y in r[2]) or sorted(loose(g(v)) for d in r[2] for v in d[1])==sorted(loose(g(v)) for d in r[2] for v in d[2]))]
    def take(k,m):
        for a,r in m.items():
            if (r[0],r[1])>(o[a][0],o[a][1]): o[a]=r+(k,)
    mem=MEM; K={}
    if os.environ.get('M9CACHE') and mem is None: import quick as mem
    if mem and len(starts)>1:
        full=pick
        for a in full():
            K[a]=f"s2|{a:x}|{mem.h((extra,starts,o[a][:3]))}"; v=mem.get(K[a])
            if v: o[a]=v; K[a]=None
        pick=lambda:[a for a in full() if K.get(a,1) is not None]
    if multiprocessing.current_process().name=='MainProcess' and not os.environ.get('SERIAL'): # one file for a worker: all starts at the same time (batch tools have their own processes)
        L=pick()
        if L:
            tree(inc)
            with multiprocessing.get_context('fork').Pool(max(2,min(len(starts)-1,(os.cpu_count() or 4)*5//8))) as p: R=p.map(_m1,[(k,path,inc,L,extra,mid) for k in starts[1:]],1)
            for k,m in R: take(k,m)
    else:
        for k in starts[1:]:
            L=pick()
            if not L: break
            take(k,match1(path,inc,L,extra,k,None,mid))
    for a,k in K.items():
        if k: mem.put(k,o[a])
    return {a:r[:3] for a,r in o.items()}
# compiler with the qsort of Mac OS X since 30 December 18:43 UTC (gcc42/b/gcc/applesort.so)
# 31 Dec: both machines use the same tools again (t9.py: live_names, other_symbol, imported)
