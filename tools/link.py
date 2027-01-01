"""link.py: puts whole source files back into the program.
For every original source file (tu.py) of which we have all functions: one C++ text -> one object with the compiler of the original -> every atom of the
object (functions, start-up routine, templates, tables, constants, exception tables, unwind entries) is put at the address it has in the original,
relocated, and compared. A file counts as linked only if all its functions are there, everything it defines is identical and nothing is left over.
At the end the program is written again with these ranges blanked and filled from our objects only, and its SHA-256 is compared with the original.
  link.py show NAME|ADDR    one file, with everything that keeps it from being linked
  link.py all [OPEN]        all files with at most OPEN functions that are not identical yet (default 0); with OPEN over 999 the run is complete and writes notes/linked.json"""
import sys,os,re,json,struct,collections,hashlib,subprocess,pickle,time,bisect
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9,fast,gen,tu,nine as g
import links_replay
class Orig:
    def __init__(s):
        s.d=open(t9.R+'/game/9mm','rb').read(); d=s.d; p=28; s.sec=[]; ind=0
        for _ in range(struct.unpack_from('<I',d,16)[0]):
            c,n=struct.unpack_from('<2I',d,p)
            if c==1:
                for k in range(struct.unpack_from('<I',d,p+48)[0]):
                    q=p+56+68*k; s.sec.append((d[q:q+16].rstrip(b'\0').decode(),d[q+16:q+32].rstrip(b'\0').decode())+struct.unpack_from('<9I',d,q+32))
            if c==11: ind=struct.unpack_from('<18I',d,p+8)[12]
            p+=n
        s.Y=tu.symbols(); s.G={}; s.L=collections.defaultdict(list); s.at=collections.defaultdict(list)
        for t,sec,desc,v,n in s.Y:
            if t in(14,15,30,31): s.L[n].append(v); s.at[v].append(n)
            if t in(15,30,31): s.G[n]=v
        s.P={} # pointer and stub slots: address -> symbol
        for x in s.sec:
            ty=x[8]&255
            if ty in(6,7,8):
                w=x[10] if ty==8 else 4
                for k in range(x[3]//w):
                    ix=struct.unpack_from('<I',d,ind+4*(x[9]+k))[0]; s.P[x[2]+k*w]=s.Y[ix][4] if ix<0x40000000 else None
        s.stub={n:a for a,n in s.P.items() if n and s.of(a)[0]=='__symbol_stub'}; s.nl={n:a for a,n in s.P.items() if n and s.of(a)[0]=='__nl_symbol_ptr'}
        s.addr=sorted(s.at); s.frames(); s.bind=binds(s)
    def of(s,a): return next((x for x in s.sec if x[2]<=a<x[2]+x[3]),None)
    def b(s,a,n):
        x=s.of(a)
        if not x: return b''
        if x[8]&255==1: return bytes(n)
        n=min(n,x[2]+x[3]-a); o=x[4]+a-x[2]; return s.d[o:o+n]
    def u(s,a):
        z=s.b(a,4); return struct.unpack('<I',z)[0] if len(z)==4 else None
    def end(s,a):
        i=bisect.bisect_right(s.addr,a); x=s.of(a); return min(s.addr[i] if i<len(s.addr) else 1<<32,x[2]+x[3])
    def frames(s):
        x=next(x for x in s.sec if x[0]=='__eh_frame'); s.fde=fdes(s.b(x[2],x[3]),x[2],None)
def binds(s):
    """{address: imported symbol} for the pointers that the system fills in (LC_DYLD_INFO)"""
    d=s.d; p=28; seg=[]; o={}; T=[]
    for _ in range(struct.unpack_from('<I',d,16)[0]):
        c,n=struct.unpack_from('<2I',d,p)
        if c==1: seg.append(struct.unpack_from('<I',d,p+24)[0])
        if c&0x7fffffff==0x22: q=struct.unpack_from('<10I',d,p+8); T=[(q[2],q[3])]
        p+=n
    for of,sz in T:
        i=of; a=0; nm=''
        while i<of+sz:
            c=d[i]; op,im=c&0xf0,c&15; i+=1
            if op==0x40: j=d.index(b'\0',i); nm=d[i:j].decode(); i=j+1
            elif op==0x20 or op==0x60: _,i=uleb(d,i)
            elif op==0x70: v,i=uleb(d,i); a=seg[im]+v
            elif op==0x80: v,i=uleb(d,i); a=(a+v)&0xffffffff
            elif op==0x90: o[a]=nm; a+=4
            elif op==0xa0: o[a]=nm; v,i=uleb(d,i); a=(a+4+v)&0xffffffff
            elif op==0xb0: o[a]=nm; a+=4+4*im
            elif op==0xc0:
                n,i=uleb(d,i); v,i=uleb(d,i)
                for _ in range(n): o[a]=nm; a=(a+4+v)&0xffffffff
    return o
def uleb(b,i):
    v=k=0
    while True:
        c=b[i]; i+=1; v|=(c&127)<<k; k+=7
        if c<128: return v,i
def fdes(b,base,rel):
    """{function: (cfa program, address of the exception table, augmentation of the CIE)}; rel(offset) -> pointer value for objects that are not linked"""
    i=0; C={}; o={}
    while i+4<=len(b):
        n=struct.unpack_from('<I',b,i)[0]
        if n==0: i+=4; continue
        c=struct.unpack_from('<I',b,i+4)[0]; e=i+4+n
        if c==0:
            k=b.index(b'\0',i+9); C[i]=(b[i+9:k].decode(),bytes(b[k+1:e])) 
        else:
            au,cb=C[i+4-c]; q=i+8; f=rel(q) if rel else (struct.unpack_from('<i',b,q)[0]+base+q)&0xffffffff
            l,q2=uleb(b,q+8); ls=0
            if l: 
                ls=struct.unpack_from('<i',b,q2)[0]
                ls=(rel(q2) if rel else (ls+base+q2)&0xffffffff) if ls else 0
            o[f]=(bytes(b[q2+l:e]),ls,au,struct.unpack_from('<I',b,q+4)[0])
        i=e
    return o
class Obj:
    """a relocatable object cut into atoms"""
    def __init__(s,p):
        d=s.d=open(p,'rb').read(); o=28; s.sec=[]; ind=0; so=ns=st=0
        for _ in range(struct.unpack_from('<I',d,16)[0]):
            c,n=struct.unpack_from('<2I',d,o)
            if c==1:
                for k in range(struct.unpack_from('<I',d,o+48)[0]):
                    q=o+56+68*k; s.sec.append((d[q:q+16].rstrip(b'\0').decode(),d[q+16:q+32].rstrip(b'\0').decode())+struct.unpack_from('<9I',d,q+32))
            if c==2: so,ns,st,_=struct.unpack_from('<4I',d,o+8)
            if c==11: ind=struct.unpack_from('<18I',d,o+8)[12]
            o+=n
        s.Y=[]
        for k in range(ns):
            x,t,se,de,v=struct.unpack_from('<IBBHI',d,so+12*k); s.Y.append((d[st+x:d.index(b'\0',st+x)].decode('latin1'),t,se,de,v))
        s.atoms=[] # [section, start, end, names, weak, global]
        for i,x in enumerate(s.sec):
            a,z=x[2],x[2]+x[3]; ty=x[8]&255; D=collections.defaultdict(list)
            for n,t,se,de,v in s.Y:
                if se==i+1 and t&14==14: D[v].append((n,de,t))
            if ty in(5,6,7,9): cut=range(a,z,4)
            elif ty in(3,): cut=range(a,z,4)
            elif ty==4: cut=range(a,z,8)
            elif ty==14 or x[0]=='__cfstring': cut=range(a,z,16)
            elif ty==2:
                cut=[]; q=a
                while q<z: cut.append(q); q=x[4]+q-a; q=d.index(b'\0',q)+1-x[4]+a
            else: cut=sorted(set(D)|({a} if z>a else set()))
            cut=[c for c in cut if c<z or c in D]
            for c,e in zip(cut,[*cut[1:],z]):
                N=D.get(c,[]); s.atoms.append([i,c,e,[n for n,_,_ in N],any(k&0x80 for _,k,_ in N),any(t&1 or t&16 for _,_,t in N)])
        s.atoms.sort(key=lambda x:(x[1],x[2]))
        s.by={}; s.starts=[x[1] for x in s.atoms]; s.R=collections.defaultdict(list)
        for i,x in enumerate(s.sec):
            k=0
            if x[8]&255 in(6,7):
                for q in range(x[3]//4):
                    ix=struct.unpack_from('<I',d,ind+4*(x[9]+q))[0]
                    s.R[s.atom(x[2]+4*q,i)].append((x[2]+4*q,'abs',('sym',s.Y[ix][0]) if ix<0x40000000 else ('loc',struct.unpack_from('<I',d,x[4]+4*q)[0]),0))
                continue
            while k<x[7]:
                w0,w1=struct.unpack_from('<2I',d,x[6]+8*k); k+=1
                if w0&0x80000000:
                    ty=(w0>>24)&15; ln=(w0>>28)&3; pc=(w0>>30)&1; at=x[2]+(w0&0xffffff); v=s.w(at,i,ln)
                    if ty in(2,4):
                        v2=struct.unpack_from('<2I',d,x[6]+8*k)[1]; k+=1; s.R[s.atom(at,i)].append((at,'diff',(w1,v2),(v-(w1-v2))&0xffffffff,ln))
                    else: s.R[s.atom(at,i)].append((at,'pc' if pc else 'abs',('loc',w1),((v+at+4 if pc else v)-w1)&0xffffffff,ln))
                    continue
                at=x[2]+w0; sn=w1&0xffffff; pc=(w1>>24)&1; ln=(w1>>25)&3; ex=(w1>>27)&1; v=s.w(at,i,ln)
                if pc: v=(v+at+(1<<ln))&0xffffffff
                if ex: s.R[s.atom(at,i)].append((at,'pc' if pc else 'abs',('sym',s.Y[sn][0]),v,ln))
                else:
                    q=s.atom(v,sn-1); b=s.atoms[q][1] if q is not None else v; s.R[s.atom(at,i)].append((at,'pc' if pc else 'abs',('loc',b),(v-b)&0xffffffff,ln))
    def w(s,at,i,ln=2):
        x=s.sec[i]; o=x[4]+at-x[2]; return struct.unpack_from('<I',s.d,o)[0] if ln==2 else s.d[o] if ln==0 else struct.unpack_from('<H',s.d,o)[0]
    def atom(s,a,i=None):
        if i is None: k=bisect.bisect_right(s.starts,a)-1; return k if k>=0 else None
        L=s.by.get(i)
        if L is None: L=s.by[i]=([x[1] for x in s.atoms if x[0]==i],[k for k,x in enumerate(s.atoms) if x[0]==i])
        k=bisect.bisect_right(L[0],a)-1; return L[1][k] if k>=0 else None
    def bytes(s,k):
        i,a,e,*_=s.atoms[k]; x=s.sec[i]; return bytearray(e-a) if x[8]&255==1 else bytearray(s.d[x[4]+a-x[2]:x[4]+e-x[2]])
O=None
def orig():
    global O
    if O is None: O=Orig()
    return O
def difference(n,a,q,b,code):
    """LINKDIFF=all|NAME: what differs, original on the left"""
    import difflib
    if not code: print(n,'\n   original',q[:160].hex(' ',4),'\n   ours    ',b[:160].hex(' ',4)); return
    X=[[f'{i.address-a:4x} {i.mnemonic} {i.op_str}'+('' if i.group(1) or i.group(2) else '  '+i.bytes.hex()) for i in m9.md.disasm(z,a)] for z in(q,b)]; k=[[l[5:] for l in x] for x in X]; print('==',n)
    for t,i,j,x,y in difflib.SequenceMatcher(None,*k,autojunk=False).get_opcodes():
        if t!='equal':
            for s in range(max(j-i,y-x)): print('   ',(X[0][i+s] if i+s<j else '').ljust(60),X[1][x+s] if x+s<y else '')
def cause(a,q,b):
    """why a function that is identical alone may differ inside its file"""
    A,B=[[(i.mnemonic,i.op_str) for i in m9.md.disasm(z,a)] for z in(q,b)]; n=lambda s:re.sub(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|xmm\d)\b','R',s)
    if len(A)==len(B):
        D=[(x,y) for x,y in zip(A,B) if x!=y]
        if not D: return 'encoding',''
        if all(x[0]==y[0] and x[0] in('call','jmp') and 'ptr' not in x[1]+y[1] for x,y in D): return 'call',D[0][0][1]+' '+D[0][1][1]
        if all(x[0]=='cmp' or x[0][0]=='j' or x[0][:3] in('set','cmo') for x,y in D): return 'cmp order',str(D[0])
        if all(x[0]==y[0] and re.sub(r'0x[0-9a-f]+|\b\d\b','N',x[1])==re.sub(r'0x[0-9a-f]+|\b\d\b','N',y[1]) for x,y in D): return 'address or number',str(D[0])
        if all(x[0]==y[0] and n(re.sub(r'0x[0-9a-f]+','N',x[1]))==n(re.sub(r'0x[0-9a-f]+','N',y[1])) for x,y in D): return 'registers',str(D[0])
    a_={x[1] for x in A if x[0]=='call'}; b_={x[1] for x in B if x[0]=='call'}
    return ('inlined' if len([x for x in A if x[0]=='call'])>len([x for x in B if x[0]=='call']) else 'not inlined' if len([x for x in A if x[0]=='call'])<len([x for x in B if x[0]=='call']) else 'other'),f'{len(A)} {len(B)}'
def link(u,obj):
    """-> (problems, {address: bytes} that the object puts into the program, statistics)"""
    o=orig(); s=Obj(obj); S,E=u['start'],u['end']; pos={}; bad=[]; ref=collections.defaultdict(set)
    kind=lambda k:s.sec[s.atoms[k][0]]
    eh={i for i,x in enumerate(s.sec) if x[0]=='__eh_frame'}; own={n:k for k,x in enumerate(s.atoms) for n in x[3]}
    todo=[]; elsewhere=set(); extra=[]; why={}
    def put(k,a,why):
        if k in pos:
            if pos[k]!=a and kind(k)[8]&255 not in(2,3,4,14): bad.append(f'{name(k)} would have to be at {pos[k]:x} and at {a:x} ({why})')
            return
        pos[k]=a; todo.append(k)
        if os.environ.get('LINKTRACE'): print('   put',name(k),hex(a),why)
    def name(k): return (s.atoms[k][3] or [f'{kind(k)[0]}+{s.atoms[k][1]-kind(k)[2]:x}'])[0]
    for k,x in enumerate(s.atoms):
        if x[0] in eh or not x[3]: continue
        tx=kind(k)[0]=='__text' or 'textcoal' in kind(k)[0] or kind(k)[0]=='__StaticInit'
        for n in x[3]:
            L=o.L.get(n,[])
            if n.startswith('__GLOBAL__I_'): L=[a for a in u['init'] if t9.info()['F'][a][0].startswith('__GLOBAL__I_')]
            if tx: L=[a for a in L if S<=a<E] or [a for a in L if x[4]]
            elif len(L)>1: L=[]
            if L:
                if tx and not S<=L[0]<E: elsewhere.add(k)
                put(k,L[0],'name'); break
        else:
            if tx: extra.append(k)
    def target(t,add,pc=False):
        """value that a reference has in the original; atom index if it goes to one that is not placed yet"""
        if t[0]=='sym':
            n=t[1]
            if n in own:
                k=own[n]
                if pc and s.atoms[k][4] and n in o.stub: return o.stub[n],None # a coalesced copy is called through its stub
                return (pos.get(k),k)
            if pc and n in o.stub: return o.stub[n],None # imported, or a coalesced copy of another file
            if n=='___dso_handle': return 0x1000,None # the start of the program, from the linker
            for D in(o.G,o.stub):
                if n in D: return D[n],None
            if n+'$UNIX2003' in o.stub: return o.stub[n+'$UNIX2003'],None
            m=re.match(r'_(?:g|sub|fn|vt|k|s)_([0-9a-f]{8})$',n) or re.match(r'_{1,2}Z(?:L|N\d*)?\d*(?:g|sub|fn|k|s)_([0-9a-f]{8})',n)
            if m: return int(m[1],16),None
            return None,None
        k=s.atom(t[1])
        if pc and k is not None and s.atoms[k][4] and s.atoms[k][1]==t[1]:
            for n in s.atoms[k][3]:
                if n in o.stub: return o.stub[n],None
        while k is not None and s.atoms[k][1]!=t[1] and k and s.atoms[k][1]>t[1]: k-=1
        return (pos[k]+t[1]-s.atoms[k][1] if k in pos else None),k
    def refs(k):
        i,a,e,*_=s.atoms[k]
        for r in s.R.get(k,[]):
            at,ty,t,add=r[:4]; ln=r[4] if len(r)>4 else 2; w=pos[k]+at-a; yield at-a,w,ty,t,add,ln
    done=set()
    def follow(*K):
      todo.extend(K)
      while todo:
        k=todo.pop()
        if k in done or k in elsewhere: continue
        done.add(k)
        for of,w,ty,t,add,ln in refs(k):
            if ty=='diff' and ln==2: # position independent code: data relative to a label in a function that has its place
                q0,q1=s.atom(t[0]),s.atom(t[1])
                if q1 in pos and q0 not in pos and q0 is not None:
                    z=o.u(w)
                    if z is None: continue
                    z=(z-add+pos[q1]+t[1]-s.atoms[q1][1]-(t[0]-s.atoms[q0][1]))&0xffffffff
                    if o.of(z) or o.of(z-1): put(q0,z,'reference')
                continue
            if ty=='diff' or ln!=2: continue
            v,q=target(t,add,ty=='pc')
            if v is None and q is not None:
                z=o.u(w)
                if z is None: continue
                if ty=='pc': z=(z+w+4)&0xffffffff
                z=(z-add-(t[1]-s.atoms[q][1] if t[0]=='loc' else 0))&0xffffffff
                if o.of(z) or o.of(z-1): put(q,z,f'reference in {name(k)}+{of:x}')
    follow()
    # Objective-C: classes, method lists and so on are only found by the runtime system; such a table lies where the original has the same references
    OC=[k for k,x in enumerate(s.atoms) if kind(k)[1]=='__OBJC' and kind(k)[0]!='__image_info' and x[2]>x[1]]; go=True
    while go:
        go=False
        for k in OC:
            if k in pos: continue
            x=next((x for x in o.sec if x[:2]==kind(k)[:2]),None); C=None; n=s.atoms[k][2]-s.atoms[k][1]
            for r in s.R.get(k,[]):
                if r[1]!='abs' or len(r)>4 and r[4]!=2 or x is None: continue
                v,_=target(r[2],r[3])
                if v is None: continue
                of=r[0]-s.atoms[k][1]; v=(v+r[3])&0xffffffff; c={a for a in range(x[2],x[2]+x[3]-n+1,4) if o.u(a+of)==v}; C=c if C is None else C&c
            if C and len(C)==1: a=C.pop(); pos[k]=a; follow(k); go=True
    for k in OC:
        if k not in pos: bad.append(f'no place for {name(k)}')
    out={}; miss=set(); W=lambda a,n:o.b(a,n)
    for k in sorted(pos):
        if k in elsewhere: continue
        b=s.bytes(k); a=pos[k]; ty0=kind(k)[8]&255
        if ty0==1 or (o.of(a) or o.of(a-1) or [0]*9)[8]&255==1:
            if any(b): bad.append(f'{name(k)}: has a value here, but is empty in the original'); continue
            if a+len(b)>o.end(a) and not kind(k)[8]&255 in(3,4): bad.append(f'{name(k)}: {len(b)} bytes, the original has room for {o.end(a)-a}')
            continue
        for of,w,ty,t,add,ln in refs(k):
            if ty=='diff':
                A=[]
                for v in t:
                    q=s.atom(v); A.append(pos[q]+v-s.atoms[q][1] if q in pos else None)
                if None in A: miss.add('?'); continue
                v=(A[0]-A[1]+add)&0xffffffff
            else:
                v,q=target(t,add,ty=='pc')
                if t[0]=='sym' and ty=='abs' and o.bind.get(w)==t[1]: v=0
                if v is None: miss.add(t[1] if t[0]=='sym' else name(q) if q is not None else '?'); continue
                v=(v+add)&0xffffffff
                if ty=='pc': v=(v-w-(1<<ln))&0xffffffff
            if ln==2: struct.pack_into('<I',b,of,v)
            elif ln==0: b[of]=v&255
            else: struct.pack_into('<H',b,of,v&0xffff)
        # imported data: the original has zeros that the system fills
        if kind(k)[0]=='__text':
            z=bytes(b).rstrip(b'\x90')
            if len(z)<len(b) and not o.b(a+len(z),max(0,min(len(b)-len(z),o.end(a)-a-len(z)))).strip(b'\0\x90'): b=z
        q=o.b(a,len(b)); same=q==bytes(b)
        if not same and len(b)>1 and kind(k)[0]!='__text' and len(b.rstrip(b'\0'))<len(b) and q[:len(b.rstrip(b'\0'))]==b.rstrip(b'\0') and a+len(b)>o.end(a): same=True; b=b.rstrip(b'\0')
        if not same:
            i=next((i for i in range(min(len(q),len(b))) if q[i]!=b[i]),min(len(q),len(b))); bad.append(f'{name(k)} at {a:x}: differs from byte {i:x} of {len(b):x}')
            if kind(k)[0]=='__text': why[a]=cause(a,q,bytes(b))
            if os.environ.get('LINKDIFF')=='all' or os.environ.get('LINKDIFF','') and os.environ['LINKDIFF'] in name(k): difference(name(k),a,q,bytes(b),kind(k)[0]=='__text')
        else: out[a]=bytes(b)
    # unwind entries and exception tables
    for i in eh:
        x=s.sec[i]; b=s.d[x[4]:x[4]+x[3]]; RR={}
        for k,L in s.R.items():
            if k is not None and s.atoms[k][0]==i:
                for r in L: RR[r[0]-x[2]]=r
        def rel(q):
            r=RR.get(q)
            if r is None: return (struct.unpack_from('<i',b,q)[0]+x[2]+q)&0xffffffff
            if r[1]=='diff': return r[2][0]+((r[3]) if r[3]<0x80000000 else 0)
            v,_=(r[2][1],0) if r[2][0]=='loc' else (s.atoms[own[r[2][1]]][1],0) ; return v
        F=fdes(b,x[2],rel)
        for f,(cfa,ls,au,n) in F.items():
            k=s.atom(f)
            if k is None or k in elsewhere or k not in pos: continue
            z=o.fde.get(pos[k])
            if z is None: bad.append(f'{name(k)}: no unwind entry in the original'); continue
            if z[0].rstrip(b'\0')!=cfa.rstrip(b'\0'): bad.append(f'{name(k)}: unwind entry differs')
            if bool(ls)!=bool(z[1]): bad.append(f'{name(k)}: exception table '+('only in ours' if ls else 'only in the original')); continue
            if ls:
                q=s.atom(ls); pos[q]=z[1]; i2,a2,e2,*_=s.atoms[q]; t=s.bytes(q)[ls-a2:]; w=z[1]; R2=[r for r in s.R.get(q,[])]
                for r in R2:
                    at=r[0]-ls
                    if at<0 or r[1]=='diff': continue
                    v,kk=target(r[2],r[3])
                    if v is None and kk is not None: pos[kk]=o.u(w+at); v=pos[kk]
                    if v is None: continue
                    v=v+r[3]
                    if r[1]=='pc': v-=w+at+4
                    struct.pack_into('<I',t,at,v&0xffffffff)
                t=bytes(t).rstrip(b'\0'); q=o.b(w,len(t))
                if q!=t:
                    i=next((i for i in range(len(t)) if i>=len(q) or t[i]!=q[i]),0); bad.append(f'{name(k)}: exception table differs from byte {i:x} of {len(t):x}')
                else: out[w]=t
    for n in sorted(miss): bad.append(f'no address for {n}')
    # the original was linked with -dead_strip (constructors that nobody calls are gone): what no placed atom refers to may be left out
    dead=[name(k) for k,x in enumerate(s.atoms) if k not in pos and x[0] not in eh and x[2]>x[1] and x[3]]
    T=[a for a in t9.info()['A'] if S<=a<E]; I=t9.info()
    PS=set(pos.values())
    for a in T:
        if a not in out and a not in PS: bad.append(f'missing: {I["F"][a][0]}')
        elif a in out:
            r=o.b(a+len(out[a]),I['NEXT'][a]-a-len(out[a]))
            if r.strip(b'\0\x90'): bad.append(f'{I["F"][a][0]}: our code ends early')
    T2=[a for a in T if a in out]
    return bad,out,dict(stripped=len(dead),text=sum(len(out[a]) for a in T2),data=sum(len(v) for a,v in out.items() if a not in T2),functions=len(T2),of=len(T),why=why)
def natural(F,text,k):
    """like Fast.asm, but the search for scratch registers goes on from function to function as in the original compiler (PEEP_START, when it is
    set, starts it again at every function)"""
    F.n+=1; p=F.w+'/x'; open(p+'.cpp','w').write(m9.conv(text))
    try: r=subprocess.run(['setarch','i686','-R',m9.G+'/cc1plus',*F.A,*fast.OPT[k],'-include',F.d+'/'+k+'/h.h',p+'.cpp','-o',p+'.s'],capture_output=True,text=True,timeout=90,env={'PATH':'/usr/bin:/bin'})
    except subprocess.TimeoutExpired: return 'took too long',None
    if r.returncode: return '\n'.join(re.sub(r'^\S*x\.cpp:','',l) for l in r.stderr.splitlines() if 'error' in l or 'sorry' in l)[:1500] or r.stderr[-300:],None
    x=open(p+'.s').read(); x=re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',x)); return None,x
OWN=[False] # True: only the headers that the file names; the header image makes the compiler write inline functions of other classes in between
def asm(F,text,k,start=''):
    """with the header image; a file that declares something in its own way gets only the headers that it names"""
    e0='-'
    if not OWN[0]:
        e0,x=natural(F,text,k) if start=='' else F.asm(text,k,start)
        if not e0: return e0,x
    p=F.w+'/y'; open(p+'.cpp','w').write(m9.conv(text))
    if not os.path.exists(F.w+'/pre.h'): open(F.w+'/pre.h','w').write(m9.PRE)
    try: r=subprocess.run([m9.G+'/cc1plus',*F.A,*fast.OPT[k],*(('-frtti',) if k=='p' else ()),'-include',F.w+'/pre.h',p+'.cpp','-o',p+'.s'],capture_output=True,text=True,timeout=90,env={'PATH':'/usr/bin:/bin',**({} if start=='' else {'PEEP_START':str(start)})})
    except subprocess.TimeoutExpired: return 'took too long',None
    if r.returncode:
        return ('\n'.join(re.sub(r'^\S*?([\w.]+:\d+:)',r'\1',l) for l in r.stderr.splitlines() if 'error' in l)[:900],None)
    return None,re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',open(p+'.s').read()))
# ---- one text for one original file
def parts(text):
    b=text.encode(); r=gen.PA.parse(b).root_node; return b,r
TYPES='struct_specifier','class_specifier','enum_specifier','union_specifier'
def same(t): return re.sub(r'\s+','',re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S))
def macro(t):
    """without HEADER_IMPLICIT(definition) and DEFINED_IN_HEADER(definition): GCC has these from the header or makes them itself (std.h)"""
    while 1:
        m=re.search(r'(?m)^(?:HEADER_IMPLICIT|DEFINED_IN_HEADER)\(',t)
        if not m: return t
        n=1; i=m.end()
        while n and i<len(t): n+={'(':1,')':-1}.get(t[i],0); i+=1
        t=t[:m.start()]+t[i:].lstrip(';')
def flat(s): return re.sub(r'(\w+::)+\1',r'\1',re.sub(r'(?:virtual|inline)(?=namespace)','',re.sub(r'namespace(\w+)\{',r'\1::',s)))
def base(n): return re.sub(r'\s','',n).split('::')[-1]
def defs(text):
    """top level pieces of a file: [(kind, text, name)]; a namespace block is opened and closed around each piece"""
    o=[]
    def walk(b,L,pre,post):
        open_=None
        for n in L:
            t=b[n.start_byte:n.end_byte].decode('utf8','replace')
            if n.type=='namespace_definition' and n.child_by_field_name('body') is not None:
                q=n.child_by_field_name('body'); nm=n.child_by_field_name('name')
                if nm is None: # piece by piece, so that what two sources declare in the same words stands there once
                    for c in q.named_children:
                        if c.type!='comment': y=b[c.start_byte:c.end_byte].decode('utf8','replace'); o.append(('decl',pre+'namespace {\n'+y+(';' if c.type in TYPES and not y.rstrip().endswith(';') else '')+'\n}'+post,'')) if y.strip()!=';' else None
                    continue
                walk(b,q.named_children,pre+'namespace '+b[nm.start_byte:nm.end_byte].decode()+' {\n','\n}'+post); continue
            if n.type=='linkage_specification' and n.child_by_field_name('body') is not None and n.child_by_field_name('body').type=='declaration_list':
                walk(b,n.child_by_field_name('body').named_children,pre+'extern "C" {\n','\n}'+post); continue
            if n.type=='function_definition':
                f=next((x for x in iter_(n) if x.type=='function_declarator'),None); d=f.child_by_field_name('declarator') if f else None
                nm=b[d.start_byte:d.end_byte].decode() if d else ''; o.append(('fn' if not re.match(r'\s*(static|inline|template)\b',t) else 'decl',pre+t+post,nm,signature(b,f,pre) if f else pre+t)); continue
            if n.type=='preproc_include': o.append(('inc',t.strip(),'')); continue
            if n.type=='comment': o.append(('comment',t,'')); continue
            if n.type in TYPES and not t.rstrip().endswith(';'): t+=';' # the parser leaves it out
            if n.type==';' or t.strip()==';':
                if o and o[-1][0]=='decl' and open_ is not None: o[-1]=('decl',pre+open_+';'+post,''); open_=None
                continue
            o.append(('decl',pre+t+post,'')); open_=t if not t.rstrip().endswith((';','}')) else None
    b,r=parts(macro(text)); walk(b,r.named_children,'',''); return o
def signature(b,f,pre):
    """namespaces, name and parameter types of a definition, without the names of the parameters"""
    o=[]; P=f.child_by_field_name('parameters'); T=lambda n:b[n.start_byte:n.end_byte].decode('utf8','replace')
    for q in (P.named_children if P else []):
        if 'parameter' not in q.type: continue
        n=q; s=T(q); v=q.child_by_field_name('default_value')
        while n is not None and n.type!='identifier': n=n.child_by_field_name('declarator') or next((c for c in n.named_children if n is not q and ('declarator' in c.type or c.type=='identifier')),None)
        e=(v.start_byte if v else q.end_byte)-q.start_byte; x=s.encode(); x=x[:n.start_byte-q.start_byte]+x[n.end_byte-q.start_byte:e] if n is not None else x[:e]; o.append(re.sub(r'\s|=$|struct\b|class\b|enum\b','',x.decode('utf8','replace')))
    return re.sub(r'\s','',pre+T(f.child_by_field_name('declarator')))+'('+','.join(o)+')'+('const' if re.search(r'\)\s*const\s*$',T(f)) else '')
def iter_(n):
    yield n
    for c in n.named_children: yield from iter_(c)
def order(F,text,A):
    """addresses of the function definitions of a file, in the order of the text (GCC writes them from the last to the first)"""
    I=t9.info(); ky=fast.okey(A[len(A)//2]); e,x=F.asm(text,ky)
    if e: e,x=asm(F,text,ky)
    if e: return None,e
    L=[]
    for n in re.findall(r'^"?([^\s":]+)"?:',x,re.M):
        a=I['N2A'].get(n)
        if a is not None and a not in L and not re.match(r'__ZT[hvc]',n): L.append(a) # adjusting entries (thunks) belong to a definition that is there anyway
    D=[(i,p) for i,p in enumerate(defs(text)) if p[0]=='fn']; o={}
    nm=lambda a:base(re.sub(r'\(.*','',re.sub(r'<[^<>]*>','',g.dem(a)).replace('operator()','operator@')))
    C=collections.defaultdict(list)
    for a in L: C[nm(a)].append(a)
    for q in C.values():
        z=[]
        for a in sorted(q):
            if z and any(re.sub(r'([CD])[0-9]E',r'\1E',I['F'][a][0])==re.sub(r'([CD])[0-9]E',r'\1E',I['F'][y][0]) for y in z): continue
            z.append(a)
        q[:]=z
    seq=collections.defaultdict(list)
    for i,p in D: seq[re.sub(r'<.*>','',base(p[2])).replace('operator()','operator@')].append(i)
    for k,ii in seq.items():
        q=[a for a in L if a in C.get(k,[])]
        if len(q)==len(ii):
            for i,a in zip(ii,reversed(q)): o[i]=a
        else:
            for i in ii: o[i]=None
    return o,None
ALT=[None]
def between(m,i):
    """(address, number) that sorts a function without an address between its neighbours in the text, for texts with falling and with rising addresses"""
    k=[j for j in sorted(m) if m[j]]
    if not k: return None
    up=sum(m[x]<m[y] for x,y in zip(k,k[1:]))*2>len(k)-1; b=[j for j in k if j<i]; f=[j for j in k if j>i]
    if up: return (m[b[-1]],i) if b else (m[f[0]],i-10**6)
    return (m[f[0]],10**6-i) if f else (m[b[-1]],-i)
def merged(F,u):
    """-> (text, problem)"""
    d=g.W(); R=files(d,u); FA={a:f for f,A in R.items() for a in A}
    seen=set(); inc=[]; dec=[]; fns={}; loose=[]; S,E=u['start'],u['end']; at={}; ALT[0]=None
    for f in sorted(R,key=lambda f:-max(R[f])):
        try: t=open(g.SRC/f).read()
        except OSError: continue
        m,e=order(F,t,R[f])
        if e: return None,f'{f} does not compile: {e[:200]}'
        for i,p in enumerate(defs(t)):
            if p[0]=='inc': inc.append(p[1]) if p[1] not in inc else None
            elif p[0]=='decl':
                if same(p[1]) not in seen: seen.add(same(p[1])); dec.append(p[1])
            elif p[0]=='fn':
                a=m.get(i)
                sg=flat(p[3])
                if sg in seen or a in FA and FA[a]!=f and FA[a] in R: continue # the text that counts is the one of the registered file
                seen.add(sg)
                if a is None: loose.append(p[1]); at[p[1]]=between(m,i); continue
                if S<=a<E: fns[a]=p[1]
                elif a not in FA: loose.append(p[1]) # defined here too, registered with another file (inline in a header of the original)
    if any(at.values()): # functions that the linker of the original threw away: at their place in the text
        X=[(a,0,x) for a,x in fns.items()]+[(*at[x],x) for x in loose if at.get(x)]
        ALT[0]='\n'.join(inc)+'\n\n'+'\n'.join(dec)+'\n\n'+'\n\n'.join(x[2] for x in sorted(X,key=lambda x:x[:2],reverse=True))+'\n\n'+'\n\n'.join(x for x in loose if not at.get(x))+'\n'
    return '\n'.join(inc)+'\n\n'+'\n'.join(dec)+'\n\n'+'\n\n'.join(fns[a] for a in sorted(fns,reverse=True))+'\n'+('\n// place unknown\n'+'\n\n'.join(loose)+'\n' if loose else ''),None
VH='#include "glitch/ps/PSConstants.h"\n'
def variants(u,t):
    o=orig()
    if not u['init']: return [t]
    a=u['init'][0]; w=o.b(a,o.end(a)-a); H=any(struct.pack('<I',v) in w for v in o.L['__ZN6glitch2psL5vHalfE']); X=any(struct.pack('<I',v) in w for v in o.L['__ZStL8__ioinit'])
    return [('#include <iostream>\n' if X and '<iostream>' not in t else '')+(VH if H and 'PSConstants.h' not in t else '')+t]
IOS='''static std::ios_base::Init __ioinit;\n'''
def own_labels(x):
    """tables of a switch have local labels, which the assembler forgets: with a name every table is a piece of its own"""
    s=''; N=set(); O_=[]
    for l in x.split('\n'):
        if l.startswith('\t.'):
            w=l.strip().split()[0]; c=s.strip().startswith(('.const','.section __TEXT,__const'))
            if w in('.text','.const','.section','.data','.const_data','.cstring','.static_data','.literal4','.literal8','.literal16','.mod_init_func','.constructor','.destructor'): s=l
            elif w=='.align' and c: O_.append(f'lP{len(O_)}:') # the padding in front of the next table does not belong to the one before
        elif l[:1]=='L' and l.endswith(':') and l[1:-1].isdigit() and s.strip().startswith(('.const','.section __TEXT,__const')): N.add(l[:-1])
        O_.append(l)
    x='\n'.join(O_)
    return re.sub(r'(?<![\w$])L\d+\b',lambda m:'lT'+m[0][1:] if m[0] in N else m[0],x) if N else x
MORE=[0] # so many declarations more in front: the original files read more headers, and the number of declarations decides some choices of registers
def build(F,u,text,start=''):
    if MORE[0]: L=text.split('\n'); i=max([k for k,l in enumerate(L) if l.startswith('#include')],default=-1)+1; text='\n'.join(L[:i]+[f'extern int more_declarations_{k};' for k in range(MORE[0])]+L[i:])
    k=fast.okey(u['start']); e,x=asm(F,text,k,start)
    if e: return None,e
    x=own_labels(x)
    x=re.sub(r'(?<!\w)LC(\d+)\b',r'lC\1',x).replace('___stack_chk_fail_local','___stack_chk_fail'); p=F.w+f'/tu{u["id"]}'; open(p+'.s','w').write(t9.as_apple(x))
    r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',p+'.s','-o',p+'.o'],capture_output=True,text=True,timeout=120)
    return (p+'.o',None) if not r.returncode else (None,'assembler: '+r.stderr[:400])
CLASH=re.compile(r"redefinition|conflict|new declaration|ambiguates|two or more data types|redeclar|previously|before '=' token|expected unqualified-id before (string|numeric) constant|expected initializer before")
def drop(q,e):
    """a text whose own declaration clashes with the shared headers (or stands there twice): without that declaration"""
    P=[]; at=0; D=defs(q)
    for p in D:
        i=q.find(p[1],at)
        if i<0: i=q.find(p[1])
        if i>=0: P.append((q.count('\n',0,i)+1,q.count('\n',0,i+len(p[1]))+1,i,p)); at=i
    for m in re.finditer(r"error: '(\w+)' was not declared in this scope",e): # defined further down in the original order
        f=next((x for x in P if x[3][0]=='fn' and x[3][2]==m[1]),None)
        if f:
            s=f[3][1]; c=s[:s.index('{',s.index('('))].rstrip(); k=c.count('{'); w=c+';'+'\n}'*k; i=min(x[2] for x in P if x[3][0]=='fn')
            if w not in q: return q[:i]+w+'\n'+q[i:]
    for m in re.finditer(r'y\.cpp:(\d+): error: (.*)',e):
        if not CLASH.search(m[2]): continue
        n=int(m[1]); L=[x for x in P if x[0]<=n<=x[1] and x[3][0]=='decl'] or [x for x in P if x[0]<=n+1<=x[1] and x[3][0]=='decl']
        if L: i=L[-1][2]; return q[:i]+q[i+len(L[-1][3][1]):]
    return None
def build_(F,u,q):
    p,e=build(F,u,q); q0,e0=q,e
    for _ in range(25):
        if not e: return p,None,q
        q=drop(q,e)
        if q is None: break
        p,e=build(F,u,q)
    return None,e0,q0
REORDER='-fno-toplevel-reorder' # the functions come out in the order of the text; with increasing addresses some files are only then like the original
def canonical(n):
    n=n.replace('(anonymous namespace)','anon').replace('operator()','operator@'); return re.sub(r'\s','',re.sub(r'^(?:[\w:<>*& ]+ )(?=[\w:~]+(?:<.*>)?\()','',n).split('(')[0])
def addresses(u,D):
    """{index of a definition: its original address} by the full name; overloads stay out"""
    A=collections.defaultdict(list); o={}
    for a in u['strong']+u['weak']: A[canonical(g.dem(a))].append(a)
    for i,p in enumerate(D):
        if p[0]!='fn': continue
        k=canonical(flat(p[3])); c=A.get(k); w=k.split('::')
        if c and (len(c)==1 or len(w)>1 and w[-1].lstrip('~')==w[-2]): o[i]=min(c)
    return o
def ascending(u,q):
    """the same text with the functions in the order of their addresses (found by astra: FINDS.md)"""
    D=defs(q); m=addresses(u,D); it=iter(sorted(m,key=m.get)); return '\n\n'.join(D[next(it)][1] if i in m else p[1] for i,p in enumerate(D))+'\n'
def salvage(F,u):
    """a file that does not compile as a whole: without the pieces that the compiler rejects.  Only for counting identical functions and for the list of
    repairs, never a linked file.  -> (text, [(file, name, message)])"""
    d=g.W(); I=t9.info(); inc=[]; dec=[]; fn=[]; seen=set(); R=files(d,u); FA={a:f for f,A in R.items() for a in A}; bare=lambda s:base(re.sub(r'<[^<>]*>','',s).replace('operator()','operator@').split('(')[0])
    for f in sorted(R,key=lambda f:-max(R[f])):
        try: D=defs(open(g.SRC/f).read())
        except OSError: continue
        T={bare(g.dem(a)) for a in R[f]}; m=addresses(u,D)
        for i,p in enumerate(D):
            k=(p[0],flat(p[3]) if p[0]=='fn' else same(p[1])); a=m.get(i)
            if p[0]=='comment' or k in seen or a in FA and FA[a]!=f or p[0]=='fn' and p[2] and bare(p[2]) not in T: continue
            seen.add(k)
            if p[0]=='inc': inc.append(p[1])
            else: (fn if p[0]=='fn' else dec).append((f,p[1],p[2],m.get(i)))
    fn.sort(key=lambda x:-(x[3] or 0)); X=dec+fn; pre=variants(u,'\n'.join(inc)+'\n')[0]; live=set(range(len(X))); log=[]
    for _ in range(40):
        e,x=asm(F,pre+'\n'.join(f'#line 1 "part{k}.cpp"\n{X[k][1]}\n' for k in sorted(live)),fast.okey(u['start']))
        if not e: return pre+'\n\n'.join(X[k][1] for k in sorted(live))+'\n',log
        r=set(); M=[]
        for l in e.splitlines():
            q=re.search(r'part(\d+)\.cpp:\d+:(?:\d+:)? (?:error|internal compiler error|sorry): *(.*)',l)
            if q and int(q[1]) in live: M.append((int(q[1]),q[2]))
        twice=[k for k,m in M if re.search(r'^(redefinition|conflicting|new declaration|multiple definition|declaration of C function)',m) and X[k][3] is None and k>=0] # two sources declare the same thing in different words: the first one stays, and only then the rest is judged
        both=[k for k,m in M if re.search(r'^(candidates are|  )',m) and k<len(dec)]
        if twice or both: live-=set(twice or both[:1]); continue
        for k,m in M:
            if k not in r and not re.search('previous(ly)? (de|)',m): r.add(k); log.append((X[k][0],X[k][2] or X[k][1][:60],m[:200]))
        if not r: log.append(('','',e[:200])); break
        live-=r
    return None,log
def owner_variant(u,t):
    """A weak dependency can bring a different unit's full source into merged().
    Preserve the local definitions and shared inline bodies. Try the original
    file boundary only as a fallback, and require a clean full link."""
    unit=u['name']
    if unit=='SoundStateManager':
        roots=re.findall(r'^#define SOURCE_ROOT [^\n]+',t,re.M)
        if len(roots)==1: return roots[0]+'\n'+t.replace(roots[0],'')
    if unit in ('glitch::scene::CBillboardSceneNode','glitch::collada::CSceneNodeAnimatorAdditive'):
        return t.replace('#include <iostream>','')
    if unit in ('glitch::gui::CGUISpriteBank','glitch::gui::CDefaultGUIElementFactory'):
        owner='CGUIEnvironment'
        t=re.sub(r'(?m)^const wchar_t\* GLITCH_XML_FORMAT_GUI_.*?;','',t)
    elif unit in ('CFpsParticleAttractionAffector','CFpsParticleSpinAffector','CFpsParticleFadeOutAffector','CFpsParticleGravityAffector','CFpsParticleSizeAffector'):
        owner='CFpsParticleRotationAffector'
    else: return t
    for d in defs(t):
        if d[0]=='fn' and owner+'::' in d[2] and t.count(d[1])==1:
            t=t.replace(d[1],'')
    return t
def one(u,F=None):
    F=F or fast.Fast(); A0=F.A
    def result(q,own,asc):
        OWN[0]=own; F.A=A0+[REORDER] if asc else A0
        try:
            p,e=build(F,u,q)
            if e: return None
            r=link(u,p); r[2]['how']=dict(own=own,ascending=asc); return (*r,q)
        finally: OWN[0]=False; F.A=A0
    better=lambda r,b:r is not None and (b is None or (not r[0],r[2]['text'],-len(r[0]))>(not b[0],b[2]['text'],-len(b[0])))
    try:
        t,e=merged(F,u); best=None; fail=e
        for own,q in [] if e else [(o,q) for o in (True,False) for q in [*(variants(u,ALT[0]) if ALT[0] else []),*variants(u,t)]]:
            OWN[0]=own; p,e,q=build_(F,u,q)
            if own and e: fail=e; continue
            if e:
                q2='\n'.join(('#include "all.h"','#include "functions.h"','#include "globals.h"',*[l for l in q.split('\n') if l.startswith('#include <')],*([VH.strip()] if VH in q else [])))+'\n\n'+'\n\n'.join(p[1] for p in defs(q) if p[0] not in('inc','comment') and not(p[0]=='decl' and re.match(r'(namespace \w+ \{\s*)*(extern\b|(struct|class)\s+[\w:]+(\s*:[^{;]*)?\s*(\{|;)|void \w+\([^{]*;$)',p[1])))
                p,e2,q2=build_(F,u,q2)
                if not e2: q,e=q2,None
            if e: fail=e; continue
            r=(*link(u,p),q); r[2]['how']=dict(own=own,ascending=False)
            if better(r,best): best=r
            if not best[0]: break
            for k in (True,False) if own else (False,):
                r=result(ascending(u,q),k,True)
                if better(r,best): best=r
                if not best[0]: break
            if not best[0]: break
        OWN[0]=False
        if best is None: # some pieces do not compile together
            q,log=salvage(F,u); left=[f'left out: {f} {n}: {m}' for f,n,m in log] or ([] if q else [fail])
            for own,asc in ((False,False),(True,True)) if q else ():
                r=result(ascending(u,q) if asc else q,own,asc)
                if better(r,best): best=r
            best=(left+best[0],*best[1:]) if best else (left,{},{},'')
            best[2]['repair']=log
        elif 0<len(best[0])<=2:
            h=best[2]['how']
            for n in (1,2,3,5,8,13):
                MORE[0]=n; r=result(best[3],h['own'],h['ascending']); MORE[0]=0
                if r and not r[0]: r[2]['how']['more']=n; best=r; break
        if best and best[0] and not best[2].get('repair') and best[3] and 'how' in best[2]:
            q=owner_variant(u,best[3])
            if q!=best[3]:
                h=best[2]['how']
                r=result(q,h['own'],h['ascending'])
                if r and not r[0]: best=r
        best=links_replay.retry(best,result,gen.PA)
        best=links_replay.retry_primary(u,best,result,g.SRC)
        return (u['id'],*best)
    except Exception as z:
        OWN[0]=False; MORE[0]=0; F.A=A0
        import traceback; return u['id'],['bug: '+traceback.format_exc()[-500:]],{},{},''
def files(d,u):
    R=collections.defaultdict(list)
    for a in u['strong']+u['weak']:
        r=d.execute('select file from fn where addr=?',(a,)).fetchone()
        if r and r[0]: R[r[0]].append(a)
    return R
def commit():
    """every linked file becomes one source file; the pieces it was written in disappear"""
    import fcntl
    U=json.load(open(t9.R+'/notes/tu.json')); res=pickle.load(open('/dev/shm/9mm/link.pkl','rb')); d=g.W(); F=fast.Fast(); n=0; sf=t9.R+'/notes/start.json'; ST=json.load(open(sf)) if os.path.exists(sf) else {}; busy={r[0] for r in d.execute("select file from unit where state='claimed'")}
    for i,(bad,out,st,text) in res.items():
        u=U[i]; R=files(d,u)
        if bad or st.get('primary_source'): continue  # keep other units' sources and weak registrations intact
        if not R:
            if str(u['start']) in ST: continue
            m=re.match(r'_?_?ZNK?(\d+)(.*)',re.sub(r'^__GLOBAL__I_','',t9.info()['F'][u['init'][-1]][0]) if u['init'] else ''); q=''
            if m: q=m[2][:int(m[1])]; r2=m[2][int(m[1]):]; k=re.match(r'(\d+)(.*)',r2)
            while m and k and re.match(r'\d',r2) and re.search(r'^\d+\w+?(\d|C[12]E|D[012]E)',r2) and q in('glitch','gameswf','vox','core','video','scene','io','gui','collada','ps','res','debugger','detail'): q+='/'+k[2][:int(k[1])]; r2=k[2][int(k[1]):]; k=re.match(r'(\d+)(.*)',r2)
            q=re.sub(r'[^\w/]','_',q) or 'file'; p='start/'+q+'.cpp'
            if p in ST.values() or (g.SRC/p).exists(): p='start/%s_%x.cpp'%(q,u['start'])
            os.makedirs((g.SRC/p).parent,exist_ok=True); open(g.SRC/p,'w').write('// Nothing else of this file was used by the program: the linker of the original left only its start-up routine.\n'+text.strip()+'\n'); ST[str(u['start'])]=p; n+=1; continue
        if any(f in busy for f in R): continue
        S,E=u['start'],u['end']; own={f:[r[0] for r in d.execute('select addr from fn where file=?',(f,))] for f in R}; f0=max(R,key=lambda f:len(R[f]))
        if len(R)==1 and all(S<=a<E for a in own[f0]) and open(g.SRC/f0).read().strip()==text.strip(): continue
        if any(not all(S<=a<E for a in A) for A in own.values()): continue # shared with another original file: later
        p=re.sub(r'_[emh]\d+(?=\.cpp$)','',f0); 
        if p!=f0 and (g.SRC/p).exists() and p not in R: p=f0
        how=st.get('how',{}); A0=F.A; OWN[0]=how.get('own',False); MORE[0]=how.get('more',0); F.A=A0+[REORDER] if how.get('ascending') else A0
        try:
            b,e=build(F,u,text)
            if e or link(u,b)[0]: continue
        finally: OWN[0]=False; MORE[0]=0; F.A=A0
        with open(g.R/'tools/git.lock','w') as l:
            fcntl.flock(l,2); open(g.SRC/(p+'.tmp'),'w').write(text.rstrip()+'\n'); os.rename(g.SRC/(p+'.tmp'),g.SRC/p)
            for f in R:
                d.execute('update fn set file=? where file=?',(p,f)); d.execute('update unit set file=? where file=?',(p,f))
                if f!=p: os.remove(g.SRC/f)
            d.commit(); g.git('add','-A','--',p,*[f for f in R if f!=p]); g.git('commit','-q','-m',f'{p}: whole file linked, {st["functions"]} functions and its data')
        n+=1; print('one file:',p,'from',list(R))
    now=json.load(open(sf)) if os.path.exists(sf) else {}; store(sf,{**now,**ST})
    with open(g.R/'tools/git.lock','w') as l: fcntl.flock(l,2); g.git('add','-A','--','start'); g.git('commit','-q','-m','files of which only the start-up routine is left')
    print(n,'files put together')
def startup():
    """files whose original sets vHalf in its start-up routine name the header that does it"""
    U=json.load(open(t9.R+'/notes/tu.json')); d=g.W(); o=orig(); n=0; busy={r[0] for r in d.execute("select file from unit where state='claimed'")}
    for u in U:
        R=files(d,u)
        if not R or not u['init']: continue
        w=o.b(u['init'][0],99)
        if not any(struct.pack('<I',v) in w for v in o.L['__ZN6glitch2psL5vHalfE']): continue
        T={f:open(g.SRC/f).read() for f in R if (g.SRC/f).exists()}
        if not T or any('PSConstants.h' in t for t in T.values()): continue
        f=max(T,key=lambda f:len(R[f]))
        if f in busy: continue
        t=T[f]; i=t.find('#include'); t=t[:i]+'#include "glitch/ps/PSConstants.h"\n'+t[i:] if i>=0 else '#include "glitch/ps/PSConstants.h"\n\n'+t
        open(g.SRC/(f+'.tmp'),'w').write(t); os.rename(g.SRC/(f+'.tmp'),g.SRC/f); n+=1
    print(n,'files name the constants header now')
def main():
    if sys.argv[1]=='commit': return commit()
    if sys.argv[1]=='startup': return startup()
    U=json.load(open(t9.R+'/notes/tu.json')); 
    if sys.argv[1]=='show':
        w=sys.argv[2]; L=[u for u in U if u['name']==w or w.startswith('0x') and u['start']<=int(w,16)<u['end']]
        for u in L:
            r=one(u); print(u['name'],hex(u['start']),r[3],len(r[1]),'problems'); print('\n'.join(x[:220] for x in r[1][:40]))
            if len(sys.argv)>3: print(r[4])
        return
    from multiprocessing import Pool
    n=int(sys.argv[2]) if len(sys.argv)>2 else 0; d=g.W(); B={r['addr']:r['bm'] or 0 for r in d.execute('select addr,bm from fn')}
    o=orig(); vh=set(o.L['__ZN6glitch2psL5vHalfE']); res={}; t0=time.time()
    L=[u for u in U if (any(a in B for a in u['strong']) or n>999 and u['init'] and any(struct.pack('<I',v) in o.b(u['init'][0],99) for v in vh)) and sum(B.get(a,1)<1 for a in u['strong'])<=n]; L.sort(key=lambda u:-len(u['strong']))
    with Pool(int(os.environ.get("LINKP","6"))) as p:
        CF='/dev/shm/9mm/link_cache.pkl'; mem=pickle.load(open(CF,'rb')) if os.path.exists(CF) else {}; K={u['id']:cachekey(d,u) for u in L}; at=time.time() # a run that is stopped goes on where it was; what did not change is not compiled again
        def save(): pickle.dump(mem,open(f'{CF}.{os.getpid()}','wb')); os.replace(f'{CF}.{os.getpid()}',CF)
        for u in L:
            if mem.get(u['id'],(0,))[0]==K[u['id']] or os.environ.get('LINKREUSE') and u['id'] in mem: res[u['id']]=mem[u['id']][1]
        new=[u for u in L if u['id'] not in res]; print(len(res),'files are as in the last run,',len(new),'to compile',flush=True)
        for i,bad,out,st,text in p.imap_unordered(one,new):
            res[i]=(bad,out,st,text); mem[i]=(K[i],res[i])
            if time.time()-at>60: save(); at=time.time()
        save()
    ok=[i for i in res if not res[i][0] and 'text' in res[i][2]]; c=collections.Counter() # without 'text' nothing was compiled at all
    for i in res:
        for x in {re.sub(r'\b[0-9a-f]+\b|_{1,2}Z\w+|\S*:(?= )','X',x)[:70] for x in res[i][0]}: c[x]+=1
    print(len(L),'files tried,',len(ok),'linked;',sum(res[i][2]['text'] for i in ok),'bytes of code,',sum(res[i][2]['data'] for i in ok),f'bytes of data; {time.time()-t0:.0f} s'); [print(v,k) for k,v in c.most_common(25)]
    for i in sorted(res,key=lambda i:len(res[i][0]))[:30]: u=U[i]; print(hex(u['start']),u['name'][:40],res[i][2],len(res[i][0]),res[i][0][:2])
    if n>999: # the library files, when one of their sources or tools is newer than the last result
        import glob; q='/dev/shm/9mm/linklib.pkl'; w=[f'{t9.R}/tools/{x}.py' for x in('linklib','libm','libs','link')]+[x for x in glob.glob(t9.R+'/src/libs/**',recursive=True) if x.endswith(('.cpp','.h'))]
        if not os.path.exists(q) or max(map(os.path.getmtime,w))>os.path.getmtime(q): r=subprocess.run([sys.executable,t9.R+'/tools/linklib.py'],capture_output=True,text=True); print('libraries:',(r.stdout.strip().splitlines() or [r.stderr[-300:]])[-1])
    # the program again, linked ranges only from our objects
    o=orig(); b=bytearray(o.d); LB=pickle.load(open('/dev/shm/9mm/linklib.pkl','rb')) if os.path.exists('/dev/shm/9mm/linklib.pkl') else {}
    for blank in(True,False):
        for z_ in LB.values(): # C libraries and gameswf, linked by linklib.py
            for a,z in z_.items(): x=o.of(a); q=x[4]+a-x[2]; b[q:q+len(z)]=bytes(len(z)) if blank else z
        for i in ok:
            for a,z in res[i][1].items(): x=o.of(a); q=x[4]+a-x[2]; b[q:q+len(z)]=bytes(len(z)) if blank else z
    h=hashlib.sha256(b).hexdigest(); print('SHA-256',h,'the original' if h==hashlib.sha256(o.d).hexdigest() else 'NOT the original')
    A=set(t9.info()['A']); src={r[0] for r in d.execute('select addr from fn where file is not null')}; sf=t9.R+'/notes/start.json'; ST=json.load(open(sf)) if os.path.exists(sf) else {}; same={a for i in res if str(U[i]['start']) in ST or any(b in src for b in U[i]['strong']+U[i]['weak']) for a in res[i][1] if a in A}; print('identical in their file:',len(same),'functions,',sum(a not in B for a in same),'of them start-up routines and templates; identical alone but not here:',sum(B[a]==1 and a not in same for a in B))
    if n>999: store(t9.R+'/notes/same.json',sorted(same))
    ok=[i for i in ok if str(U[i]['start']) in ST or files(d,U[i])]; LJ=t9.R+'/notes/linked.json'
    if n>999: # only a complete run says which files are linked
        old=json.load(open(LJ)) if os.path.exists(LJ) else {}; now={str(U[i]['start']):dict(name=U[i]['name'],end=U[i]['end'],**{k:v for k,v in res[i][2].items() if k not in('why','repair')}) for i in ok}
        store(LJ,now); lost=[x['name'] for a,x in old.items() if a not in now]
        if lost: print('no longer linked:',len(lost),lost[:20])
        import units; print('FILES:',units.count())
        store(t9.R+'/notes/how.json',{str(U[i]['start']):r[2]['how'] for i,r in res.items() if r[2].get('how')}) # headers (own: only those that the file names) and order that gave the most; every later build of the file uses them
        q=[dict(unit=hex(U[i]['start']),name=U[i]['name'],file=f,function=n,error=m,identical_alone=sum(B.get(a)==1 for a in U[i]['strong'])) for i,r in res.items() for f,n,m in r[2].get('repair',[])]; q.sort(key=lambda x:(-x['identical_alone'],x['unit'])); store(t9.R+'/notes/repair.json',q); print('to repair:',len(q),'pieces that keep',len({x['unit'] for x in q}),'files from compiling (notes/repair.json)')
    else: print('partial run: linked.json stays as it is')
    q=f'/dev/shm/9mm/link{"" if n>999 else "_part"}.pkl'; pickle.dump(res,open(q+'.new','wb')); os.replace(q+'.new',q)
STAMP=[None]
def cachekey(d,u):
    """everything that the result for a file depends on: its sources, the headers, the tools"""
    if STAMP[0] is None:
        h=hashlib.sha1()
        for b,_,F in sorted(os.walk(g.INC[1])):
            for f in sorted(F):
                if f.endswith('.h'): h.update(f.encode()+open(b+'/'+f,'rb').read())
        for f in ('link','links_replay','fast','m9','t9','gen','nine'): h.update(open(f'{t9.R}/tools/{f}.py','rb').read())
        h.update(os.path.realpath(fast.O+'/now').encode()); STAMP[0]=h.hexdigest()
    h=hashlib.sha1((STAMP[0]+json.dumps(u,sort_keys=True)).encode())
    primary=links_replay.PRIMARY.get(u['id'])
    if primary and (g.SRC/primary).is_file(): h.update((g.SRC/primary).read_bytes())
    for f,A in sorted(files(d,u).items()): h.update((f+str(A)).encode()+(open(g.SRC/f,'rb').read() if (g.SRC/f).exists() else b''))
    return h.hexdigest()
def store(p,x):
    """in one step, so that a reader never sees half a file"""
    q=f'{p}.{os.getpid()}'; json.dump(x,open(q,'w')); os.replace(q,p)
if __name__=='__main__': main()
