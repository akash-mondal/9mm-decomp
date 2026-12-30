# t9.py: job builder, small linker for i386 Mach-O objects, and the test of a rewritten function
import os,sys,struct,pickle,subprocess,json,re,tempfile,hashlib,bisect
R=os.path.expanduser('~/9mm-private'); O='/dev/shm/9mm/t'; HB=os.path.dirname(os.path.abspath(__file__))+'/h'
def hb(p,k=''):
    d=open(p,'rb').read(); H=struct.unpack_from('<16I',d); o=64+64+4*H[3]+12*H[4]+48*H[5]+4*H[6]; m=0
    for i in range(H[7]):
        v=struct.unpack_from('<i',d,o+8*i)[0]; m=max(m,v)
    return HB+k+('' if m<0x1a00 else '64' if m<0xf000 else '512')
CORP='/dev/shm/9mm/corpus'
_I=None
def info():
    global _I
    if _I is None:
        _I=pickle.load(open(O+'/info.pkl','rb')); _I['N2A']={n:a for a,l in _I['F'].items() for n in l}; _I['A2S']={v:k for k,v in _I['stubs'].items()}
        _I['real']=open(O+'/real.bin','rb').read(); _I['A']=sorted(_I['F']); im=R+'/tools/imports.json'; _I['imp']=json.load(open(im)) if os.path.exists(im) else {}
    return _I
SELF=0x27a0 # calls of a function to itself go here (program start, a trap), so that they are recorded like any other call
BI={}
for i,n in {1:'memcpy',2:'memmove',3:'memset',4:'strlen',5:'strcmp',6:'strncmp',7:'strcpy',8:'strcat',9:'memcmp',10:'strcasecmp',11:'strchr',12:'strstr',13:'atoi',14:'tolower',15:'toupper',16:'strncpy',60:'__cxa_throw'}.items(): BI['_'+n]=i
BI['__Unwind_Resume']=60; BI['_abort']=60; BI['___assert_rtn']=60; BI['_exit']=60
for i,n in enumerate('sin cos sqrt atan2 pow fmod acos asin tan floor ceil exp log atan'.split()): BI['_'+n+'f']=20+i; BI['_'+n]=40+i
def fr_of(I,t):
    v=I['votes'].get(t); inf=I['INF'].get(t)
    if inf and inf['fr'] : return 1
    if v and sum(v)>=1 and v[1]*2>sum(v): return 1
    return 0
_AR={}; _IW={}
def import_words(n):
    """argument words of an imported function, None if unknown"""
    if not _IW:
        _IW['']=None
        for x in json.load(open(R+'/platform/imports.json')):
            if x.get('ret') is None: continue
            k=0
            for y in x['args']: k+=1 if '*' in y or '&' in y else 2 if re.search(r'\bdouble\b|long long|int64|off_t|CGPoint|CGSize|NSPoint|NSSize|CFRange|NSRange',y) else 4 if re.search(r'Rect\b',y) else 1
            _IW[x['name']]=12 if x.get('varargs') else k
    return _IW.get(n)
def args_of(a):
    """argument words a function reads, or passes on by jumping to another function"""
    if a in _AR: return _AR[a]
    I=info(); X=I['INF'][a]; AR={w:set(k) for w,k in X['args'].items()}; q=[x for x in X['tail'] if x]; sn=set()
    while q:
        x=q.pop()
        if x in sn: continue
        sn.add(x); y=I['INF'].get(x)
        if y: [AR.setdefault(w,set(k)) for w,k in y['args'].items()]; q+=[z for z in y['tail'] if z]
        elif x in I['stubs']: k=import_words(I['stubs'][x]); [AR.setdefault(w,{0}) for w in range(3 if k is None else k)]
    if 0 in X['tail']: [AR.setdefault(w,{0}) for w in range(4)] # jump through a pointer
    _AR[a]=AR; return AR
_BO={}
def boolish(f):
    """byte fields that the code only tests for zero or passes on, and those it really looks at"""
    if f in _BO: return _BO[f]
    import capstone
    I=info(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); L=[(x.mnemonic,x.op_str) for x in md.disasm(I['real'][f-0x1000:I['NEXT'][f]-0x1000],f)]; yes=set(); no=set()
    R8={'al':'eax','bl':'ebx','cl':'ecx','dl':'edx','ah':'eax','bh':'ebx','ch':'ecx','dh':'edx'}
    for i,(m,o) in enumerate(L):
        q=re.search(r'byte ptr \[(e[a-ds][xi]|edi)(?: ([+-]) (0x[0-9a-f]+|\d+))?\]',o)
        if not q: continue
        d=int(q[3],0)*(-1 if q[2]=='-' else 1) if q[3] else 0; ok=False
        if m=='cmp' and re.search(r', 0$',o): ok=True
        elif m=='mov' and o.startswith('byte'): ok=re.search(r', (0|1|[a-d][lh])$',o) is not None
        elif m in('mov','movzx'):
            r=o.split(',')[0]; full=R8.get(r,r); names={full,*[k for k,v in R8.items() if v==full]}; ok=True
            for mm,oo in L[i+1:i+9]:
                w=re.findall(r'\b(?:e?[a-d][xlh]|e[sd]i|e[bs]p)\b',oo)
                if not names&set(w): continue
                p=oo.split(', ')
                if mm=='test' and len(p)==2 and p[0]==p[1]: continue
                if mm=='mov' and p[-1] in names and p[0].endswith(']') and not names&set(re.findall(r'\w+',p[0])): continue
                if mm in('mov','movzx','xor','lea','pop') and p[0] in names and (not names&set(re.findall(r'\w+',p[-1])) or p[0]==p[-1]): break
                if mm=='xor' and p[-1]=='1': continue
                if mm=='movzx' and p[-1] in names: continue
                ok=False; break
        (yes if ok else no).add(d)
    _BO[f]=(yes,no); return _BO[f]
_SG={}
def boolret(t):
    """does this function return bool, according to the headers?"""
    if not _SG:
        try: g=pickle.load(open('/dev/shm/9mm/typed.pkl','rb'))['sig']; _SG.update({a:x[0]=='_Bool' for a,x in g.items()}); _SG['sig']=g
        except OSError: _SG[0]=False
    return _SG.get(t,False)
def parbool(a):
    """argument words that are bool parameters, according to the headers"""
    boolret(a); o=[]; w=0
    for p in _SG.get('sig',{}).get(a,(0,0,()))[2]:
        if re.match(r'struct \w+ a\d+$',p): return [] # by value: size not known here
        if p.startswith('_Bool') and '*' not in p: o.append(w)
        w+=2 if re.match(r'(double|long long|unsigned long long) (?!\*)',p) else 1
    return o
def job(a,extra=()):
    I=info(); X=I['INF'][a]; W=I['W']
    # code that really runs: the function plus inline/template functions it reaches
    run=[a]; seen={a}; cal={}; 
    while run:
        f=run.pop(); fi=I['INF'][f]
        for r,(t,m,fr,s4) in fi['sites'].items():
            if t is None: continue
            if t in W and t not in seen and len(seen)<400: seen.add(t); run.append(t)
            elif t not in W or t==a: cal[t]=1
        for t in fi['tail']:
            if t in W and t not in seen and len(seen)<400: seen.add(t); run.append(t)
            elif t: cal[t]=1
    sites={}; kinds={}; imm=set(); fimm=set(); glob={}
    for f in seen:
        fi=I['INF'][f]
        for r,(t,m,fr,s4) in fi['sites'].items(): sites[r]=(r,m,(1 if fr else 0)|(2 if I['real'][r-0x1000:r-0xffe]==b'\x84\xc0' else 0))
        for dp,k in fi['kinds'].items(): kinds.setdefault(dp,set()).update(k)
        imm|=fi['imm']; fimm|=fi['fimm']
        for v,k in fi['glob']:
            if k in('mem4','mem8','mem16') or (k=='addr' and f==a): glob[v&~3]=1
    BY=set(); BN=set()
    for f in seen: y,n=boolish(f); BY|=y; BN|=n
    BY-=BN; ks=[]
    for dp in BY: kinds.setdefault(dp,set())
    for dp,k in kinds.items():
        x=(32 if 32 in k else 0)|(64 if dp in BY else 0); k=k-{32}
        ks.append((dp&0xffffffff,x|(1|(16 if 0 in k else 0) if 1 in k else 2 if 2 in k else (3 if 3 in k else 4 if 4 in k else 0)|(16 if 0 in k else 0))))
    ks=ks[:1500]; imm=list(imm)[:400]; fimm=[x for x in fimm if x==x][:200]
    def safe(v): # globals that may be given a pointer: zero at start, no functions or vtables
        return (0x5165a0<=v<0x51d720 or 0x558e20<=v<0x59a000 or v>=0x59e000) and v&3==0
    g=[v for v in glob if safe(v)][:250]
    C=[]
    for t in sorted(cal,key=lambda t:SELF if t==a else t):
        fl=0; b=0; rd=[0]*4; wr=[0]*4; mask=0
        if t in I['stubs']:
            n=I['stubs'][t]; b=BI.get(re.sub(r'\$.*','',n),0); im=I['imp'].get(n)
            if im: mask=im.get('mask',0); rd=im.get('rd',rd); wr=im.get('wr',wr); fl|=1 if im.get('fr') else 0
            elif fr_of(I,t): fl|=1
            k=import_words(n)
            if k is not None and k<12: mask=(1<<min(16,k))-1; fl|=64
        elif t in I['INF']:
            ti=I['INF'][t]; nr=min(3,ti['reg']); fl|=nr<<4; rd=(ti['rd'] if not nr else [0]*4); wr=(ti['wr'] if not nr else [0]*4); mask=(1<<nr)-1; fl|=1 if fr_of(I,t) else 0
            for w in args_of(t): mask|=1<<(w+nr) if w+nr<16 else 0
            if ti['ret']==4: mask|=1
            fl|=128 if boolret(t) else 0
            fl|=64 # the mask is complete: other words are not read by the callee
        if (t in I['INF'] and I['INF'][t]['ret']==4) or (t in I['stubs'] and I['pop'].get(t)): fl|=2
        C.append(struct.pack('<4I4I4I',SELF if t==a else t,fl,b,mask,*[x&0xffffffff for x in rd],*[x&0xffffffff for x in wr]))
    AR=args_of(a)
    NR=min(3,X['reg']); ar={w+NR:k for w,k in AR.items()}; ar.update({i:{0} for i in range(NR)}); na=min(32,max(ar)+1 if ar else 0); ak=bytearray(64)
    if X['ret']==4: na=max(na,1)
    for w,k in ar.items():
        if w<32: ak[w]=1 if 1 in k and 0 not in k and 9 not in k else 2 if 2 in k else 0
    if NR==0:
        for w in parbool(a):
            if w<32 and ak[w]==0: ak[w]=6
    for w in range(31):
        if ak[w]==2 and (w==0 or ak[w-1] not in(2,)): ak[w+1]=5
    mu=X['mut']; st=max(1,len(mu)//400); mu=mu[::st][:400]
    M=b''.join(struct.pack('<2I8s',o,min(8,len(b)),b[:8]) for o,b in mu if len(b)<=8); nm=len(M)//16
    bb=sorted(X['bb']|{a})
    code=bytearray(I['real'][a-0x1000:I['NEXT'][a]-0x1000])
    for r,(t,*_) in X['sites'].items():
        if t==a and code[r-5-a]==0xe8: struct.pack_into('<i',code,r-4-a,SELF-r)
    fixes=[(a,bytes(code))]
    fx=b''.join(struct.pack('<2I',x,len(y)) for x,y in fixes); fb=b''.join(y+b'\0'*(-len(y)%4) for x,y in fixes)
    h=struct.pack('<16I',0x4a4f4239,a,I['NEXT'][a]-a,len(bb),len(sites),len(C),len(g),len(ks),len(imm),len(fimm),nm,na,fr_of(I,a)|(2 if re.search(r'D[012]Ev$',I['F'][a][0]) else 0),X['ret'],len(fixes),NR)
    return h+bytes(ak)+struct.pack('<%dI'%len(bb),*bb)+b''.join(struct.pack('<3I',*sites[r]) for r in sorted(sites))+b''.join(C)+struct.pack('<%dI'%len(g),*g)+b''.join(struct.pack('<2I',*k) for k in ks)+struct.pack('<%dI'%len(imm),*imm)+struct.pack('<%df'%len(fimm),*fimm)+M+fx+fb
def sh(cmd,t=60):
    try: r=subprocess.run(cmd,capture_output=True,timeout=t,env={'STARTS':O+'/starts.bin','REAL':O+'/real.bin','PATH':'/usr/bin:/bin'})
    except subprocess.TimeoutExpired: return {'error':'timeout'}
    s=r.stdout.decode('latin1').strip().split('\n')[-1]
    try: return json.loads(s)
    except Exception: return {'error':'harness exit %s %s'%(r.returncode,s[:200])}
def gen(a,secs=1.0,force=False):
    os.makedirs(CORP,exist_ok=True); p=f'{CORP}/{a:08x}'
    if not force and os.path.exists(p+'.json'): return json.load(open(p+'.json'))
    open(p+'.job','wb').write(job(a)); r=sh([hb(p+'.job'),'gen',O+'/image.bin',p+'.job',p+'.in',str(secs)],secs*4+20); r['addr']=a
    json.dump(r,open(p+'.json.tmp','w')); os.rename(p+'.json.tmp',p+'.json'); return r
# ---- linker
class LinkError(Exception): pass
def resolve(n):
    I=info()
    if n.endswith('$self'): return SELF
    if n in I['N2A']: return I['N2A'][n]
    if n in I['A2S']: return I['A2S'][n]
    if n in I['D']: return I['D'][n]
    if n in I['ext']: return I['ext'][n]
    m=re.match(r'(.*)([CD])([12])(E.*)$',n) # complete and base constructors have the same code
    for k in ([m[1]+m[2]+'21'[int(m[3])-1]+m[4]] if m else []):
        if k in I['N2A']: return I['N2A'][k]
    for k in(n+'$UNIX2003',): 
        if k in I['A2S']: return I['A2S'][k]
    m=re.match(r'_(?:g|sub|fn|vt|k|s)_([0-9a-f]{8})$',n)
    if m: return int(m[1],16)
    m=re.match(r'_{1,2}Z(?:L|N\d*)?\d*(?:g|sub|fn|k|s)_([0-9a-f]{8})',n)
    if m: return int(m[1],16)
    return None
def link(objf,want):
    d=open(objf,'rb').read(); nc=struct.unpack_from('<I',d,16)[0]; o=28; secs=[]; so=ns=st=0; ind=0
    for _ in range(nc):
        c,s=struct.unpack_from('<2I',d,o)
        if c==1:
            for i in range(struct.unpack_from('<I',d,o+48)[0]):
                q=o+56+68*i; secs.append((d[q:q+16].rstrip(b'\0').decode(),)+struct.unpack_from('<9I',d,q+32))
        if c==2: so,ns,st,ss=struct.unpack_from('<4I',d,o+8)
        if c==0xb: ind=struct.unpack_from('<18I',d,o+8)[12]
        o+=s
    B=0x10000000; size=max([x[1]+x[2] for x in secs]+[0]); size=(size+4095)&~4095; m=bytearray(size)
    for x in secs:
        if (x[7]&0xff) not in(1,) and x[2]: m[x[1]:x[1]+x[2]]=d[x[3]:x[3]+x[2]]
    sy=[]
    for i in range(ns):
        sx,t,se,de,v=struct.unpack_from('<IBBHI',d,so+12*i); sy.append((d[st+sx:d.index(b'\0',st+sx)].decode('latin1'),t,se,de,v))
    I=info(); addr=[]; miss=[]; entry=None
    for n,t,se,de,v in sy:
        und=(t&0xe)==0
        if und:
            r=resolve(n)
            if r is None: miss.append(n)
            addr.append(r or 0)
        else:
            isdata=se and secs[se-1][0]!='__text'
            if n==want: entry=v; addr.append(SELF); continue
            r=None
            if not isdata:
                r=I['N2A'].get(n)
                if r is None:
                    q=re.match(r'(.*)([CD])([12])(E.*)$',n)
                    if q: r=I['N2A'].get(q[1]+q[2]+'21'[int(q[3])-1]+q[4])
                if r is not None and r==I['N2A'].get(want): r=SELF
                if r is None: r=I['A2S'].get(n)
            if isdata: r=I['D'].get(n,I['ext'].get(n))
            addr.append(r if r is not None else B+v)
    if entry is None: raise LinkError(f'the file does not define {want}; it defines: '+', '.join(n for n,t,se,de,v in sy if se and secs[se-1][0]=="__text")[:600])
    if miss: raise LinkError('unknown names (not in the original program): '+', '.join(miss[:12]))
    P=lambda a:struct.unpack_from('<I',m,a)[0]
    for x in secs:
        base=x[1]
        if (x[7]&0xff)==6 or (x[7]&0xff)==7:
            for k in range(x[2]//4):
                ix=struct.unpack_from('<I',d,ind+4*(x[8]+k))[0]
                if ix<0x40000000: struct.pack_into('<I',m,base+4*k,addr[ix])
                else: struct.pack_into('<I',m,base+4*k,P(base+4*k)+B)
            continue
        i=0
        while i<x[6]:
            w0,w1=struct.unpack_from('<2I',d,x[5]+8*i); i+=1
            if w0&0x80000000:
                ty=(w0>>24)&15; ln=(w0>>28)&3; pc=(w0>>30)&1; at=base+(w0&0xffffff); val=w1
                if ty in(2,4):
                    i+=1; continue  # difference of two local addresses stays as it is
                if ty==0 and ln==2: struct.pack_into('<I',m,at,(P(at)+B)&0xffffffff if not pc else P(at)); continue
                raise LinkError('relocation type %d'%ty)
            at=base+w0; sn=w1&0xffffff; pc=(w1>>24)&1; ln=(w1>>25)&3; ex=(w1>>27)&1; ty=w1>>28
            if ln!=2: raise LinkError('short relocation')
            if ex:
                t=addr[sn]; v=P(at)
                if pc: v=(v+at+4+t-(B+at+4))&0xffffffff
                else: v=(v+t)&0xffffffff
                struct.pack_into('<I',m,at,v)
            elif pc: # call of another function of the same file: goes to the original one, if there is one
                v=(P(at)+at+4)&0xffffffff
                for (n,tt,se,de,vv),ad in zip(sy,addr):
                    if vv==v and se and (tt&0xe)==0xe and ad!=B+vv: struct.pack_into('<I',m,at,(ad-(B+at+4))&0xffffffff); break
            elif not pc:
                v=P(at); t=v+B  # points into a section: may be a symbol that belongs to the original
                for (n,tt,se,de,vv),ad in zip(sy,addr):
                    if vv==v and se==sn and ad!=B+vv: t=ad; break
                struct.pack_into('<I',m,at,t&0xffffffff)
    return struct.pack('<4I',B+entry,0,0,0)+bytes(m)
CC=['clang-18','-target','i386-apple-macosx10.7','-mdynamic-no-pic','-fno-exceptions','-fno-rtti','-ffp-contract=off','-fno-strict-aliasing','-fwrapv','-fno-builtin','-fno-stack-protector','-mno-sse4.1','-D_GLIBCXX_EXTERN_TEMPLATE=0','-w','-nostdinc','-isystem',R+'/stl/include','-isystem',R+'/stl/include/i386-apple-darwin11','-isystem',R+'/stl/cinclude','-isystem',R+'/libs/boost-1.39.0/boost_1_39_0','-isystem',os.popen('clang-18 -print-resource-dir').read().strip()+'/include']
def pch(op,inc):
    # the standard and boost headers, compiled once and kept in memory
    h=R+'/src/include/std.h'
    if not os.path.exists(h) or not any('src/include' in i for i in inc): return []
    f=f'{O}/std{op}.pch'
    if not os.path.exists(f) or os.path.getmtime(f)<os.path.getmtime(h):
        q=f'{f}.{os.getpid()}'; r=subprocess.run(CC+[op,'-x','c++-header',h,'-o',q]+inc,capture_output=True,text=True)
        if r.returncode: return []
        os.rename(q,f)
    return ['-include-pch',f]
def compile_(src,out,inc,opt='-O1',x=()):
    r=subprocess.run(CC+[opt,'-c',src,'-o',out]+inc+pch(opt,inc)+list(x),capture_output=True,text=True,timeout=120)
    if r.returncode: raise LinkError('compile error:\n'+r.stderr[:3000])
RT={'void':0,'bool':1,'u8':1,'i8':1,'char':1,'u16':2,'i16':2,'int':3,'i32':3,'u32':3,'ptr':3,'i64':4,'u64':4,'float':5,'double':5,'f32':5,'f64':5}
def objs(src,inc,opts=('-O1','-O2')):
    """compile once; returns {opt: object bytes file}, {symbol: result type}"""
    import concurrent.futures as cf
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t')
    r=subprocess.run(CC+['-O2','-S','-emit-llvm','-Xclang','-disable-llvm-passes',src,'-o',d+'/ir']+inc+pch('-O2',inc),capture_output=True,text=True,timeout=120)
    if r.returncode: drop(d); raise LinkError('compile error:\n'+r.stderr[:5000])
    ir=open(d+'/ir').read(); N=info()['N2A']; W=info()['W']; S=info()['A2S']
    # functions that are separate in the original stay separate; inline and template code may be inlined as the compiler likes
    decl=[]
    def orig(s):
        n=s.replace('\\01',''); n=n if s.startswith('\\01') else '_'+n; a=N.get(n)
        if a is None:
            q=re.match(r'(.*)([CD])([12])(E.*)$',n)
            if q: a=N.get(q[1]+q[2]+'21'[int(q[3])-1]+q[4])
        return a
    def ni(m):
        a=orig(m[2]); h,b=m[0].split('\n',1)
        # library functions the original imports (std::string) are never inlined in it
        if a is None and '_'+m[2] in S: h=re.sub(r' (#\d+)',r' noinline \1',h,count=1)
        if a is not None and a not in W: h=re.sub(r' (#\d+)',r' noinline \1',h,count=1)
        if a is not None:
            c=re.sub(r'@("?)'+re.escape(m[2])+r'\1\(',lambda q:'@"'+m[2]+'$self"(',b)
            if c!=b: decl.append('declare void @"'+m[2]+'$self"()'); b=c
        return h+'\n'+b
    ir=re.sub(r'^define (.*?)@"?([^\s"(]+)"?\([^\n]*\n.*?^\}',ni,ir,flags=re.M|re.S); open(d+'/x.ll','w').write(ir+'\n'+'\n'.join(sorted(set(decl)))+'\n')
    def one(k):
        r=subprocess.run(['clang-18','-target','i386-apple-macosx10.7',k,'-mdynamic-no-pic','-ffp-contract=off','-mno-sse4.1','-w','-c','-x','ir',d+'/x.ll','-o',f'{d}/{k}.o'],capture_output=True,text=True,timeout=120)
        if r.returncode: raise LinkError('compile error:\n'+r.stderr[:3000])
    with cf.ThreadPoolExecutor(2) as x: list(x.map(one,opts))
    T={}
    for m in re.finditer(r'^define (.*?)@"?([^\s"(]+)"?\((.*)$',ir,re.M):
        h=m[1].split(); ty=[w for w in h if re.fullmatch(r'void|i\d+|ptr|float|double|x86_fp80|\{.*|\[.*|<.*',w)]; ty=ty[0] if ty else 'i32'
        n=m[2].replace('\\01',''); n=n if n.startswith('_') and m[2].startswith('\\01') else '_'+n
        T[n]={'void':0,'i1':1,'i8':1,'i16':2,'i32':3,'ptr':3,'i64':4,'float':5,'double':5,'x86_fp80':5}.get(ty,3)
    return d,T
def drop(d):
    import shutil; shutil.rmtree(d,ignore_errors=True)
def testobj(a,d,rt,opts=('-O1','-O2')):
    I=info(); g=gen(a)
    if g.get('error') or not g.get('inputs'): return {'verdict':'NOINPUT','gen':{'blocks':g.get('blocks',0),'covered':0,'inputs':0}}
    res={'gen':{k:g[k] for k in('inputs','blocks','covered','mutants','killed','missing')},'verdict':'PASS'}; p=f'{CORP}/{a:08x}'
    for op in opts:
        bl=None; e=None
        for n in I['F'][a]:
            try: bl=link(f'{d}/{op}.o',n); break
            except LinkError as ex: e=e or ex
        if bl is None: return {'verdict':'ERROR','error':str(e)}
        b=f'{d}/{a:08x}{op}.b'; open(b,'wb').write(bl); r=sh([hb(p+'.job','t'),'test',O+'/image.bin',p+'.job',p+'.in',b,str(rt)],60)
        if r.get('error'): return {'verdict':'ERROR','error':r['error'],'opt':op}
        if r['failed']: res.update(verdict='FAIL',opt=op,failed=r['failed'],fails=r['fails']); break
    return res
def test(a,src,ret,inc,opts=('-O1','-O2')):
    try: d,T=objs(src,inc,opts)
    except LinkError as e: return {'verdict':'ERROR','error':str(e)}
    try: return testobj(a,d,RT[ret],opts)
    finally: drop(d)
if __name__=='__main__':
    I=info(); a=I['N2A'].get(sys.argv[2]) or int(sys.argv[2],16)
    if sys.argv[1]=='gen': print(gen(a,float(sys.argv[3]) if len(sys.argv)>3 else 1.0,True))
    else: print(json.dumps(test(a,sys.argv[3],sys.argv[4],sys.argv[5:]),indent=1))
