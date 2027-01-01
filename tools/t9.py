# t9.py: job builder, small linker for i386 Mach-O objects, and the test of a rewritten function
import os,sys,struct,pickle,subprocess,json,re,tempfile,hashlib,bisect
R=os.path.expanduser('~/9mm-private'); O='/dev/shm/9mm/t'; HB=os.path.dirname(os.path.abspath(__file__))+'/h'
def hb(p,k=''):
    d=open(p,'rb').read(); H=struct.unpack_from('<16I',d); o=64+64+4*H[3]+12*H[4]+52*H[5]+4*H[6]; m=0
    for i in range(H[7]):
        v=struct.unpack_from('<i',d,o+8*i)[0]; m=max(m,v)
    return HB+k+('' if m<0x1a00 else '64' if m<0xf000 else '512')
CORP='/dev/shm/9mm/corpus2' # corpus holds the inputs in the job format before stage 2
_I=None
def info():
    global _I
    if _I is None:
        _I=pickle.load(open(O+'/info.pkl','rb')); _I['N2A']={n:a for a,l in _I['F'].items() for n in l}; _I['A2S']={v:k for k,v in _I['stubs'].items()}
        _I['real']=open(O+'/real.bin','rb').read(); _I['A']=sorted(_I['F']); im=R+'/tools/imports.json'; _I['imp']=json.load(open(im)) if os.path.exists(im) else {}
    return _I
SELF=0x27a0 # calls of a function to itself go here (program start, a trap), so that they are recorded like any other call
PURE=0x27b0 # stands for __cxa_pure_virtual in vtables: a trap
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
_PW={}
def sym_parts(sym):
    """class or namespace, method name, parameter types of a symbol"""
    if not _PW.get(''): most_words('__Z1fv',0)
    d=_PW[''].get(sym,'')
    if not d.endswith((')',') const')): return None
    con=d.endswith('const'); d=d[:d.rindex(')')]; k=0; i=len(d)
    while i>0:
        i-=1; k+=(d[i]==')')-(d[i]=='(')
        if k<0: break
    P=[]; k=0; c=''
    for x in d[i+1:]:
        k+=(x in '<([')-(x in '>)]')
        if x==',' and k==0: P.append(c.strip()); c=''
        else: c+=x
    P+=[c.strip()] if c.strip() else []; h=d[:i]; k=0; cut=-1
    for j,x in enumerate(h):
        k+=(x in '<(')-(x in '>)')
        if x==' ' and k==0: h=h[j+1:]; break # result type of a template function
    k=0
    for j,x in enumerate(h):
        k+=(x in '<(')-(x in '>)')
        if h[j:j+2]=='::' and k==0: cut=j
    return (h[:cut] if cut>=0 else ''),h[cut+2 if cut>=0 else 0:],P,con
def words_of(t):
    """size of a type in words, 0 if unknown"""
    import typed
    if not _SG: boolret(0)
    if t in('double','long long','unsigned long long'): return 2
    if t.endswith('*') or re.fullmatch(r'(unsigned |signed )?(int|long|float|bool|short)|float|bool|unsigned|(\w+::)*E[A-Z_0-9]+',t): return 1
    x=_SG.get('def',{}).get(typed.sid(t)); return (x[0]+3)//4 if x else 0
_RT={}
def result_words(a):
    """size of the object that a function returns by hidden pointer, from the result type in the headers, 0 if unknown"""
    if not _RT:
        _RT[0]=''
        for d,_,F in os.walk(R+'/src/include'):
            for f in F:
                if f.endswith('.h'):
                    for m in re.finditer(r'^\s*(?:virtual |static |inline )*(?:const )?([\w:<>, *]+?) ?\b(?:\w+|operator[^\w\s(]+)\([^\n]*// (?:slot \S+ )?0x([0-9a-f]+)',open(d+'/'+f).read(),re.M): _RT[int(m[2],16)]=m[1]
    t=_RT.get(a,'')
    if re.fullmatch(r'(std::)?w?string|(glitch::core::)?string[cw]|boost::intrusive_ptr<.*>',t): return 1
    if re.match(r'std::(vector|set|map|list|deque)<',t): return {'v':3,'s':6,'m':6,'l':2,'d':10}[t[5]]
    if not t or '*' in t: return 0
    w=words_of(t)
    if w: return w
    k=[x for x in _SG.get('def',{}) if x.endswith('__'+t.split('::')[-1])]; return (_SG['def'][k[0]][0]+3)//4 if len(k)==1 else 0
_FL={}
def room(sym,a,hidden):
    """how many words behind each of the first four argument words a callee can fill, from the types: a constructor of std::string fills one word, not its neighbours"""
    if sym in _FL: return _FL[sym]
    x=sym_parts(sym) if sym.startswith('__Z') else None; r=[16]*4
    if x:
        cl,n,P,con=x; L=[min(32,result_words(a) or 32)] if hidden else []; sg=_SG.get('sig',{}).get(a) if _SG or boolret(0) or 1 else None
        w=words_of(cl) if cl else 0
        if w and not (sg and not any(q.endswith('*this') for q in sg[2])): L.append(0 if con else min(w,16))
        for y in P:
            m=re.match(r'(.*?)( const)?([*&])$',y)
            if m: L.append(0 if m[2] else (min(words_of(m[1]),16) or 16) if m[1] not in('char','void','unsigned char','wchar_t') else 16)
            elif y in('double','long long','unsigned long long'): L+=[16,16]
            elif words_of(y)<=1: L.append(16)
            else: L+=[16]*max(1,words_of(y))
        r=(L+[16]*4)[:4]
    _FL[sym]=r; return r
def most_words(sym,hidden):
    """the most argument words that a C++ function of this symbol can take (with `this`), None if a parameter is an object by value"""
    if sym in _PW: return _PW[sym]
    if not sym.startswith('__Z'): return None
    if not _PW.get(''):
        L=sorted({n for v in info()['F'].values() for n in v if n.startswith('__Z')}|{n for n in info()['A2S'] if n.startswith('__Z')})
        o=subprocess.run(['c++filt','-_'],input='\n'.join(L),capture_output=True,text=True).stdout.split('\n'); _PW['']=dict(zip(L,o))
    d=_PW[''].get(sym,''); r=None
    if d.endswith((')',') const')) and not d.startswith(('vtable','guard','typeinfo')):
        d=d[:d.rindex(')')]; k=0; i=len(d)
        while i>0: # the last parameter list
            i-=1; k+=(d[i]==')')-(d[i]=='(')
            if k<0: break
        P=[]; k=0; c=''
        for x in d[i+1:]:
            k+=(x in '<([')-(x in '>)]')
            if x==',' and k==0: P.append(c); c=''
            else: c+=x
        P+=[c] if c.strip() else []; r=0 if re.match(r'__ZSt\d',sym) else 1 # std::name is a free function: no `this`
        for y in P:
            y=y.strip()
            if re.fullmatch(r'std::\w+_iterator_tag',y) and y==P[-1].strip(): continue # empty struct as the last argument: its byte is never written
            if y.startswith('__gnu_cxx::__normal_iterator<') and y.endswith('>'): r+=1; continue # holds one pointer
            if y.endswith(('*','&')): r+=1
            elif y in('double','long long','unsigned long long'): r+=2
            elif re.fullmatch(r'(unsigned |signed )?(char|short|int|long|bool|float)|unsigned|bool|wchar_t|(\w+::)*E[A-Z_0-9]+',y): r+=1
            else: r=None; break
    _PW[sym]=r=None if r is None else r+(1 if hidden else 0); return r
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
    top=[most_words(n,X['ret']==4) for n in I['F'][a]]
    if top and None not in top: AR={w:k for w,k in AR.items() if w<max(top)}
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
        try: g=pickle.load(open('/dev/shm/9mm/typed.pkl','rb'))['sig']; _SG.update({a:x[0]=='_Bool' for a,x in g.items()}); _SG['sig']=g; _SG['def']=pickle.load(open('/dev/shm/9mm/typed.pkl','rb'))['def']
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
    # library functions that GCC can expand in place (strcmp with a constant): the rewrite may call them where the original has no call
    for t,n in I['stubs'].items():
        if 0<BI.get(re.sub(r'\$.*','',n),0)<60: cal[t]=1
    C=[]
    for t in sorted(cal,key=lambda t:SELF if t==a else t):
        fl=0; b=0; rd=[0]*4; wr=[0]*4; mask=0
        if t in I['stubs']:
            n=I['stubs'][t]; b=BI.get(re.sub(r'\$.*','',n),0); im=I['imp'].get(n)
            if im: mask=im.get('mask',0); rd=im.get('rd',rd); wr=im.get('wr',wr); fl|=1 if im.get('fr') else 0
            elif fr_of(I,t): fl|=1
            k=import_words(n)
            if k is None or k>=12:
                q=most_words(n,I['pop'].get(t))
                if q is not None: k=q
            if k is not None and k<12: mask=(1<<min(16,k))-1; fl|=64
        elif t in I['INF']:
            ti=I['INF'][t]; nr=min(3,ti['reg']); fl|=nr<<4; rd=(ti['rd'] if not nr else [0]*4); wr=(ti['wr'] if not nr else [0]*4); mask=(1<<nr)-1; fl|=1 if fr_of(I,t) else 0
            for w in args_of(t): mask|=1<<(w+nr) if w+nr<16 else 0
            if ti['ret']==4: mask|=1
            fl|=128 if boolret(t) else 0
            fl|=64 # the mask is complete: other words are not read by the callee
        if (t in I['INF'] and I['INF'][t]['ret']==4) or (t in I['stubs'] and I['pop'].get(t)): fl|=2
        nm_=I['stubs'].get(t) or I['F'][t][0]
        if (I['stubs'].get(t) or I['F'][t][0]) in('__ZdlPv','__ZdaPv'): b=17 # delete of a null pointer does nothing: GCC tests before the call, clang does not
        C.append(struct.pack('<4I4I4I4B',SELF if t==a else t,fl,b,mask,*[x&0xffffffff for x in rd],*[x&0xffffffff for x in wr],*room(nm_,t,fl&2)))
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
    try: r=subprocess.run(cmd,capture_output=True,timeout=t,env={'STARTS':O+'/starts.bin','REAL':O+'/real.bin','PATH':'/usr/bin:/bin',**({'DBGC':os.environ['DBGC']} if 'DBGC' in os.environ else {})})
    except subprocess.TimeoutExpired: return {'error':'timeout'}
    if 'DBGC' in os.environ: sys.stderr.write(r.stderr.decode('latin1'))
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
_IM={}
def imported(n):
    """a library function that the original only names in its data (vtables of <sstream>): an address of its own that no code of the original can have"""
    if n not in _IM:
        if not _IM: _IM['']=open(f'{R}/game/9mm','rb').read()
        _IM[n]=0xf0000000+16*len(_IM) if (re.match(r'__Z(T[VTISv]|N|NK|Z|ZN|ZNK)?S[a-z]',n) or b'\0'+n.encode()+b'\0' in _IM['']) and n not in info()['N2A'] else None # names of the standard library: only calling one is a difference
    return _IM[n]
def resolve(n):
    I=info()
    if n.endswith('$self'): return SELF
    if n=='___cxa_pure_virtual': return PURE
    if n=='___dso_handle': return 0x1000 # the image itself: only passed on to __cxa_atexit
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
    return imported(n)
def stubs_of(a):
    """stub addresses that the original function (with the inline code it reaches) calls"""
    if a in _ST: return _ST[a]
    I=info(); W=I['W']; q=[a]; seen={a}; o=set()
    while q:
        fi=I['INF'][q.pop()]
        for t in [x[0] for x in fi['sites'].values()]+list(fi['tail']):
            if t in I['stubs']: o.add(t)
            elif t in W and t not in seen: seen.add(t); q.append(t)
    _ST[a]=o; return o
_ST={}
_AX=dict(zip('add or adc sbb and sub xor cmp test'.split(),(5,0xd,0x15,0x1d,0x25,0x2d,0x35,0x3d,0xa9)))
def as_apple(x):
    """the assembler of the original encodes test REG,REG with the operands the other way round, and an address as immediate for eax with the short opcode"""
    x=re.sub(r'\t(add|or|adc|sbb|and|sub|xor|cmp|test)l\t\$([^\s,]*[A-Za-z_][^\s,]*), ?%eax$',lambda m:m[0] if re.fullmatch(r'-?0x[0-9a-fA-F]+',m[2]) else '\t.byte\t0x%02x\n\t.long\t%s'%(_AX[m[1]],m[2]),x,flags=re.M)
    return re.sub(r'(\ttest[bwl]?\t)(%\w+), ?(%\w+)$',r'\1\3, \2',x,flags=re.M)
_TW={}
def twin(n,want,at=None):
    """a static function that several original files have under one name: the copy in the source file of the function `want`"""
    if not _TW:
        F=info()['F']; c={}; w={}
        for k,l in F.items():
            for x in l: c.setdefault(x,[]).append(k)
        for i,u in enumerate(json.load(open(R+'/notes/tu.json'))):
            for k in u['strong']+u['weak']+u.get('init',[]): w[k]=i
        _TW['c']={x:l for x,l in c.items() if len(l)>1}; _TW['w']=w
    l=_TW['c'].get(n); w=_TW['w']; f=w.get(at or info()['N2A'].get(want))
    if not l or f is None: return None
    l=[k for k in l if w.get(k)==f]
    return l[0] if len(l)==1 else None
_DT={}
def data_twin(n,want,at=None):
    """a static table that several original files have under one name: the copy that the original function `want` itself uses (it can only reach that of its own file)"""
    if not _DT:
        d=open(R+'/game/9mm','rb').read(); o=28
        if d[:4]==b'\xca\xfe\xba\xbe':
            for i in range(struct.unpack_from('>I',d,4)[0]):
                c,_,of,sz,_=struct.unpack_from('>5I',d,8+20*i)
                if c==7: d=d[of:of+sz]
        o=28; S={}
        for _ in range(struct.unpack_from('<I',d,16)[0]):
            c,z=struct.unpack_from('<2I',d,o)
            if c==2:
                so,ns,st,_=struct.unpack_from('<4I',d,o+8)
                for i in range(ns):
                    x,t,se,_,v=struct.unpack_from('<IBBHI',d,so+12*i)
                    if t&0xe0==0 and t&0xe==0xe: S.setdefault(d[st+x:d.index(b'\0',st+x)].decode('latin1'),set()).add(v)
            o+=z
        _DT['all']=sorted({v for l in S.values() for v in l}); _DT['twins']={x:l for x,l in S.items() if len(l)>1}
    l=_DT['twins'].get(n)
    if not l: return None
    I=info(); a=at or I['N2A'].get(want)
    if a is None: return None
    w=I['real'][a-0x1000:I['NEXT'][a]-0x1000]
    A=_DT['all']; f=set()
    for i in range(len(w)-3):
        k=bisect.bisect_right(A,struct.unpack_from('<I',w,i)[0])-1
        if k>=0 and A[k] in l: f.add(A[k])
    return f.pop() if len(f)==1 else None
def link(objf,want,at=None):
    """at: address of the original function, for names that many files have (start-up routines, ___tcf_N)"""
    weak=lambda n:info()['A2S'][n] if n in info()['A2S'] and n in info()['N2A'] and info()['A2S'][n] in stubs_of(info()['N2A'][want]) else None
    ky=(objf,os.stat(objf).st_mtime_ns,os.stat(objf).st_ino,os.stat(objf).st_size); hit=_LK.get(ky)
    if hit: d,secs,so,ns,st,ind,sy,img,rel=hit; m=bytearray(img); B=0x10000000; return _link2(objf,want,weak,d,secs,ind,sy,m,rel,B,at)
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
    rel=[struct.unpack_from('<%dI'%(2*x[6]),d,x[5]) if x[6] else () for x in secs]
    if len(_LK)>3: _LK.clear()
    _LK[ky]=(d,secs,so,ns,st,ind,sy,bytes(m),rel); return _link2(objf,want,weak,d,secs,ind,sy,m,rel,B,at)
_LK={}
def live_names(want,sy,secs,rel,m,d,ind,miss):
    """those of the missing names that something alive refers to. The linker drops weak functions and tables that nobody uses (the original was linked with
    dead_strip: boost::throw_exception and the exception classes behind lexical_cast are not in it). Alive: the function under test, every name of the original,
    everything that is not weak, and what these refer to, the exception tables included. Only called when a name is missing."""
    I=info(); place={}
    for k,(n,t,se,de,v) in enumerate(sy):
        if se and (t&0xe)==0xe: place.setdefault(se,{}).setdefault(v,[]).append(n)
    order={k:sorted(c) for k,c in place.items()}
    def atom(v): # names of the thing that lies at an address of the object file
        for k,x in enumerate(secs,1):
            if x[1]<=v<x[1]+max(x[2],1):
                if (x[7]&0xff) in(6,7,8):
                    ix=struct.unpack_from('<I',d,ind+4*(x[8]+(v-x[1])//(x[9] or 4)))[0]
                    return [sy[ix][0]] if ix<0x40000000 else ['*%d'%k]
                o=order.get(k); i=bisect.bisect_right(o,v)-1 if o else -1
                return place[k][o[i]] if i>=0 else ['*%d'%k]
        return []
    refs={}
    for x,w in zip(secs,rel):
        if (x[7]&0xff) in(6,7,8): continue
        i=0
        while i<x[6]:
            w0,w1=w[2*i],w[2*i+1]; i+=1
            if w0&0x80000000:
                at=x[1]+(w0&0xffffff); to=atom(w1)
                if (w0>>24)&15 in(2,4): to=to+atom(w[2*i+1]); i+=1
            else:
                at=x[1]+w0
                if (w1>>27)&1: to=[sy[w1&0xffffff][0]]
                else:
                    v=struct.unpack_from('<I',m,at)[0]
                    if (w1>>24)&1: v=(v+at+4)&0xffffffff
                    to=atom(v)
            for a in atom(at): refs.setdefault(a,set()).update(to)
    kind={n:(se,de) for n,t,se,de,v in sy if se}
    todo=[n for n,(se,de) in kind.items() if n==want or (secs[se-1][0]!='__eh_frame' and (not de&0x80 or n in I['N2A'] or n in I['A2S'] or n in I['D']))]+['*%d'%k for k,x in enumerate(secs,1) if x[0]!='__eh_frame']
    live=set()
    while todo:
        n=todo.pop()
        if n in live: continue
        live.add(n); todo+=refs.get(n,())
        if n+'.eh' in kind: todo.append(n+'.eh')
    return sorted(miss&live)
DS=[]
def other_symbol(a,b): # does another data symbol of the original start in a+1..b?
    if not DS: DS.extend(sorted(set(x for x in info()['D'].values() if isinstance(x,int))))
    j=bisect.bisect_right(DS,a); return j<len(DS) and DS[j]<=b
MASKS={struct.pack('<4I',*q) for q in((0x7fffffff,0,0,0),(0x80000000,0,0,0),(0,0x80000000,0,0),(0xffffffff,0x7fffffff,0,0))}
def other_mask(c,a): # c, 16 bytes of ours, is a sign or absolute value mask of the compiler, and the original has something else at a
    if c not in MASKS: return False
    import m9; return m9.image(a,16)!=c
def _link2(objf,want,weak,d,secs,ind,sy,m,rel,B,at=None):
    I=info(); addr=[]; miss=[]; entry=None
    for n,t,se,de,v in sy:
        und=(t&0xe)==0
        if und:
            r=weak(n) or resolve(n)
            if r is None: miss.append(n)
            addr.append(r or 0)
        else:
            isdata=se and secs[se-1][0] not in('__text','__StaticInit') # the start-up routine is code in a section of its own
            if n==want: entry=v; addr.append(SELF); continue
            r=None
            if not isdata:
                r=weak(n) or twin(n,want,at) or I['N2A'].get(n)
                if r is None:
                    q=re.match(r'(.*)([CD])([12])(E.*)$',n)
                    if q: r=I['N2A'].get(q[1]+q[2]+'21'[int(q[3])-1]+q[4])
                if r is not None and r==I['N2A'].get(want): r=SELF if n in I['N2A'] else None # the other variant of a constructor that the original has only once: our own code
                if r is None: r=I['A2S'].get(n)
            if isdata: r=data_twin(n,want,at) or I['D'].get(n,I['ext'].get(n))
            addr.append(r if r is not None else B+v)
    if entry is None: raise LinkError(f'the file does not define {want}; it defines: '+', '.join(n for n,t,se,de,v in sy if se and secs[se-1][0]=="__text")[:600])
    if miss: miss=live_names(want,sy,secs,rel,m,d,ind,set(miss))
    if miss: raise LinkError('unknown names (not in the original program): '+', '.join(miss[:12]))
    P=lambda a:struct.unpack_from('<I',m,a)[0]
    own={}; sec={} # own: place -> first symbol there that belongs to the original; sec: section -> places in order, with the symbol that counts
    for (n,tt,se,de,vv),ad in zip(sy,addr):
        if se and (tt&0xe)==0xe:
            if ad!=B+vv: own.setdefault(vv,ad)
            c=sec.setdefault(se,{}); q=ad!=B+vv
            if vv not in c or (q and not c[vv][0]): c[vv]=(q,ad)
    ks={k:sorted(c) for k,c in sec.items()}
    for x,w in zip(secs,rel):
        base=x[1]
        if (x[7]&0xff)==6 or (x[7]&0xff)==7:
            for k in range(x[2]//4):
                ix=struct.unpack_from('<I',d,ind+4*(x[8]+k))[0]
                if ix<0x40000000: struct.pack_into('<I',m,base+4*k,addr[ix])
                else: struct.pack_into('<I',m,base+4*k,P(base+4*k)+B)
            continue
        i=0
        while i<x[6]:
            w0,w1=w[2*i],w[2*i+1]; i+=1
            if w0&0x80000000:
                ty=(w0>>24)&15; ln=(w0>>28)&3; pc=(w0>>30)&1; at=base+(w0&0xffffff); val=w1
                if ty in(2,4):
                    i+=1 # difference of two local addresses: stays as it is, unless the first is something that belongs to the original (position independent code)
                    if x[0]=='__text' and ln==2:
                        ad=own.get(val)
                        if ad is not None: struct.pack_into('<I',m,at,(P(at)+ad-B-val)&0xffffffff)
                    continue
                if ty==0 and ln==2:
                    v=P(at) # symbol + offset; w1 is the address of the symbol
                    if not pc:
                        t=v+B
                        ad=own.get(val)
                        if ad is not None: t=ad+v-val
                        struct.pack_into('<I',m,at,t&0xffffffff)
                    continue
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
                ad=own.get(v)
                if ad is not None: struct.pack_into('<I',m,at,(ad-(B+at+4))&0xffffffff)
            elif not pc:
                v=P(at); t=v+B  # points into a section: may be a symbol that belongs to the original
                k=ks.get(sn,()); j=bisect.bisect_right(k,v)
                if j:
                    vv=k[j-1]; ad=sec[sn][vv][1]
                    if ad!=B+vv and (vv==v or secs[sn-1][0]!='__text' and v-vv<{'__literal4':4,'__literal8':8,'__literal16':16}.get(secs[sn-1][0],1<<30) and (vv==v or not other_symbol(ad,ad+v-vv) and not other_mask(bytes(m[v:v+16]),ad+v-vv))): t=ad+v-vv   # also an address in the middle of a table (vtable+8, VTT+4); not beyond the next symbol of the original: that is an unnamed constant of ours
                struct.pack_into('<I',m,at,t&0xffffffff)
    return struct.pack('<4I',B+entry,0,0,0)+bytes(m)
CC=['clang-18','-target','i386-apple-macosx10.7','-mdynamic-no-pic','-fno-exceptions','-fno-rtti','-ffp-contract=off','-fno-strict-aliasing','-fwrapv','-fno-builtin','-fno-stack-protector','-mno-sse4.1','-D_GLIBCXX_EXTERN_TEMPLATE=0','-w','-nostdinc','-isystem',R+'/stl/include','-isystem',R+'/stl/include/i386-apple-darwin11','-isystem',R+'/stl/cinclude','-isystem',R+'/libs/boost-1.40.0/boost_1_40_0','-isystem',os.popen('clang-18 -print-resource-dir').read().strip()+'/include']
def pch(op,inc):
    # the standard and boost headers, compiled once and kept in memory
    h=R+'/src/include/std.h'
    if not os.path.exists(h) or not any('src/include' in i for i in inc): return []
    f=f'{O}/std{op}.pch'
    if not os.path.exists(f) or os.path.getmtime(f)<max(os.stat(x).st_ctime for x in [h]+[R+'/stl/include/bits/'+y for y in('stl_vector.h','basic_string.h','basic_string.tcc')]):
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
        if '_'+m[2] in S: h=re.sub(r' (#\d+)',r' noinline \1',h,count=1)
        if a is not None and a not in W: h=re.sub(r' (#\d+)',r' noinline \1',h,count=1)
        if a is not None:
            c=re.sub(r'@("?)'+re.escape(m[2])+r'\1\(',lambda q:'@"'+m[2]+'$self"(',b)
            if c!=b: decl.append('declare void @"'+m[2]+'$self"()'); b=c
        return h+'\n'+b
    # the difference of two pointers is an exact division; GCC computes it as shift and multiplication by the inverse. The same here, so that ranges whose
    # length is no multiple of the element size (inputs have them) give the same number
    def exact(m):
        n=int(m[4]); k=(n&-n).bit_length()-1; q=n>>k; t='%xd'+re.sub(r'\W','_',m[1])
        if n<=0: return m[0]
        return f'  {m[1]} = ashr i32 {m[3]}, {k}' if q==1 else f'  {t} = ashr i32 {m[3]}, {k}\n  {m[1]} = mul i32 {t}, {pow(q,-1,2**32)}'
    ir=re.sub(r'^  (%\S+) = (sdiv exact) i32 (\S+), (\d+)',exact,ir,flags=re.M)
    # square roots are one instruction (sqrtss, sqrtsd) in the original: Darwin's GCC has no errno for mathematics, and the program imports no such function
    for f,t,k in(('sqrtf','float','f32'),('sqrt','double','f64')):
        if '_'+f in S: continue
        q=re.sub(rf'(call (?:\w+ )*?{t} )@{f}\(',rf'\1@llvm.sqrt.{k}(',ir)
        if q!=ir: ir=q; decl.append(f'declare {t} @llvm.sqrt.{k}({t})')
    # variables that exist in the original stay, even if they are only written
    D=info()['D']; ir=re.sub(r'^(@"?([^\s"]+)"? = )internal (?=(?:unnamed_addr |local_unnamed_addr )?global )',lambda m:m[1] if '_'+m[2] in D else m[0],ir,flags=re.M)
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
def recal(old,new):
    """the stored job with the callee table of the new one: the order of the globals must stay as it was when the inputs were made"""
    def at(d): H=struct.unpack_from('<16I',d); o=128+4*H[3]+12*H[4]; return o,o+52*H[5],H[5]
    a,b,_=at(old); c,e,n=at(new); d=bytearray(old[:a]+new[c:e]+old[b:]); struct.pack_into('<I',d,20,n); return bytes(d)
def testobj(a,d,rt,opts=('-O1','-O2')):
    I=info(); g=gen(a)
    if g.get('error') or not g.get('inputs'): return {'verdict':'NOINPUT','gen':{'blocks':g.get('blocks',0),'covered':0,'inputs':0}}
    res={'gen':{k:g[k] for k in('inputs','blocks','covered','mutants','killed','missing')},'verdict':'PASS'}; p=f'{CORP}/{a:08x}'; pj=f'{d}/{a:08x}.job'; open(pj,'wb').write(recal(open(p+'.job','rb').read(),job(a)))
    for op in opts:
        bl=None; e=None
        for n in I['F'][a]:
            try: bl=link(f'{d}/{op}.o',n); break
            except LinkError as ex: e=e or ex
        if bl is None: return {'verdict':'ERROR','error':str(e)}
        b=f'{d}/{a:08x}{op}.b'; open(b,'wb').write(bl); r=sh([hb(pj,'t'),'test',O+'/image.bin',pj,p+'.in',b,str(rt)],60)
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
