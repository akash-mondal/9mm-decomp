# prep.py: analyses the program once: writes image.bin (all ordinary functions filled with int3) and info.pkl
import struct,re,os,json,pickle,sys,bisect,collections,time
from multiprocessing import Pool
from capstone import *; from capstone.x86 import *
R=os.path.expanduser('~/9mm-private'); OUT='/dev/shm/9mm/t'; os.makedirs(OUT,exist_ok=True)
d=open(R+'/game/9mm','rb').read()
nc=struct.unpack_from('<I',d,16)[0]; o=28; secs=[]; segs=[]
for _ in range(nc):
    c,s=struct.unpack_from('<2I',d,o)
    if c==1:
        segs.append(struct.unpack_from('<4I',d,o+24)); n=struct.unpack_from('<I',d,o+48)[0]
        for i in range(n):
            q=o+56+68*i; secs.append((d[q:q+16].rstrip(b'\0').decode(),)+struct.unpack_from('<9I',d,q+32))
    if c==2: so,ns,st,ss=struct.unpack_from('<4I',d,o+8)
    if c==0xb: dy=struct.unpack_from('<18I',d,o+8)
    o+=s
LO,HI=0x1000,0x5a0000
img=bytearray(HI-LO)
for va,vs,fo,fs in segs[1:4]: img[va-LO:va-LO+fs]=d[fo:fo+fs]
def sname(i): 
    x=struct.unpack_from('<I',d,so+12*i)[0]; return d[st+x:d.index(b'\0',st+x)].decode('latin1')
F={};W=set();D={}
for i in range(ns):
    sx,t,se,de,v=struct.unpack_from('<IBBHI',d,so+12*i)
    if t&0xe0 or (t&0xe)!=0xe: continue
    n=sname(i)
    if se==1:
        F.setdefault(v,[]).append(n)
        if de&0x80: W.add(v)
    else: D[n]=v
T=secs[0]; TEND=T[1]+T[2]; A=sorted(F); NEXT={a:(A[i+1] if i+1<len(A) else TEND) for i,a in enumerate(A)}
ind=dy[12]; stubs={}; ext={}; extn=0x59e000
for x in secs:
    ty=x[7]&0xff
    if ty in(6,7,8):
        sz=x[9] if ty==8 else 4
        for k in range(x[2]//sz):
            ix=struct.unpack_from('<I',d,ind+4*(x[8]+k))[0]
            if ix>=0x40000000: continue
            nm=sname(ix)
            if ty==8: stubs[x[1]+k*sz]=nm
            elif ty==6:
                a=x[1]+4*k
                if nm in D: struct.pack_into('<I',img,a-LO,D[nm])
                else:
                    if nm not in ext: ext[nm]=extn; extn+=16
                    struct.pack_into('<I',img,a-LO,ext[nm]+(8 if nm.startswith('__ZTVN10') else 0) if 0 else ext[nm])
real=bytes(img)
RAW=lambda a,n:real[a-LO:a-LO+n]
PAR={X86_REG_EAX:0,X86_REG_AL:0,X86_REG_AX:0,X86_REG_EDX:1,X86_REG_DL:1,X86_REG_DX:1,X86_REG_ECX:2,X86_REG_CL:2,X86_REG_CX:2}
REG={X86_REG_EAX:0,X86_REG_ECX:1,X86_REG_EDX:2,X86_REG_EBX:3,X86_REG_ESI:4,X86_REG_EDI:5}
SMEM={'movss','addss','subss','mulss','divss','comiss','ucomiss','cvtss2sd','cvttss2si','sqrtss','minss','maxss','cvtps2pd','fld32'}
def ana(a):
    md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; end=NEXT[a]
    ins=list(md.disasm(RAW(a,end-a),a)); I={'calls':{},'sites':{},'glob':set(),'kinds':{},'imm':set(),'fimm':set(),'ret':0,'args':{},'bb':set(),'fr':0,'rd':[0]*4,'wr':[0]*4,'mut':[],'tail':set(),'ind':0,'ebp':1,'cov':0}
    noframe=not any(x.mnemonic=='push' and x.op_str=='ebp' for x in ins[:4]); sd=0; regw=set(); I['reg']=0; I['xmmin']=0; xw=set(); first=True; track={}; stk={}; starts=set(x.address for x in ins); covered=0; prevf=False; jt=[]; lastcall=None
    last=ins[-1] if ins else None
    for ix,x in enumerate(ins):
        covered+=x.size; m=x.mnemonic; ops=x.operands
        if m in('nop','int3','hlt','ud2') : prevf=False if m!='nop' else prevf
        if first: # registers read before they are written: local functions with register arguments
            for op in ops:
                rs=[(op.reg,op.access)] if op.type==X86_OP_REG else [(op.mem.base,1),(op.mem.index,1)] if op.type==X86_OP_MEM else []
                for r,ac in rs:
                    r2=PAR.get(r)
                    if r2 is not None and ac&1 and r2 not in regw and m!='push' and not(m in('xor','sub','sbb') and len(ops)==2 and ops[0].type==ops[1].type==X86_OP_REG and ops[0].reg==ops[1].reg): I['reg']=max(I['reg'],r2+1)
                    if X86_REG_XMM0<=r<=X86_REG_XMM2 and ac&1 and r not in xw and m not in('xorps','pxor','movss','movsd','cvtss2sd','cvtsd2ss','cvtsi2ss','cvtsi2sd','movaps') : I['xmmin']=1
                    if X86_REG_XMM0<=r<=X86_REG_XMM2 and ac&1 and r not in xw and m in('movss','movsd','movaps') and op is ops[-1] and len(ops)==2: I['xmmin']=1
            for op in ops:
                if op.type==X86_OP_REG and op.access&2:
                    if op.reg in PAR: regw.add(PAR[op.reg])
                    if X86_REG_XMM0<=op.reg<=X86_REG_XMM7: xw.add(op.reg)
            if m in('cdq','cwde','cpuid','rdtsc'): regw|={0,1,2}
            if m=='call' or m[0]=='j' or m=='ret': first=False if m in('call','jmp','ret') else first
        for op in ops:
            if op.type!=X86_OP_MEM: 
                if op.type==X86_OP_IMM and m not in('call',) and m[0]!='j':
                    v=op.imm&0xffffffff
                    if LO<=v<HI: 
                        if v>=0x514000 and m!='cmp': I['glob'].add((v,'addr'))
                        elif m=='cmp' or v<0x20000: I['imm'].add(v)
                    elif m in('cmp','and','test','sub','add') and op.size: I['imm'].add(v if v<0x80000000 else v)
                continue
            mm=op.mem; b,idx,dp=mm.base,mm.index,mm.disp
            if b==0 and idx==0:
                v=dp&0xffffffff
                if v>=0x514000 and v<HI:
                    I['glob'].add((v,'mem%d'%op.size))
                    if v<0x514a1c: I['glob'].add((struct.unpack('<I',RAW(v,4))[0],'mem4'))
                elif v<0x514000 and v>=0x446880 and m[-2:]=='ss': I['fimm'].add(struct.unpack('<f',RAW(v,4))[0])
                continue
            if b==X86_REG_ESP and noframe and idx==0 and dp-sd>=4 and op.access&CS_AC_READ:
                w=(dp-sd-4)//4; I['args'].setdefault(w,set()).add(1 if m in SMEM or (m[0]=='f' and op.size==4) else 2 if op.size==8 else 0)
            if b in(X86_REG_ESP,): 
                if op.access&CS_AC_WRITE and idx==0 and dp>=0: 
                    for w in range(max(1,op.size//4)): stk[dp//4+w]=m
                continue
            fk=None
            if m in SMEM or (m[-2:]=='ss' and op.size==4): fk=1
            elif m in('fld','fadd','fmul','fsub','fdiv','fcomp','fstp') : fk=1 if op.size==4 else 2
            elif m[-2:]=='sd' and op.size==8 : fk=2
            elif op.size==1: fk=3
            elif op.size==2: fk=4
            if b==X86_REG_EBP:
                if dp>=8 and idx==0:
                    w=(dp-8)//4
                    if m!='lea' and op.access&CS_AC_READ:
                        for q in range(max(1,min(op.size,16)//4)): I['args'].setdefault(w+q,set()).add(fk or 0)
                    elif m=='lea': I['args'].setdefault(w,set()).add(9)
                continue
            if m!='lea' and -0x400<=dp<0x7f000: I['kinds'].setdefault(dp,set()).add(fk or 0); idx and I['kinds'][dp].add(32)
            if b in track and idx==0 and 0<=dp<128 and m!='lea':
                k=track[b]; bit=1<<(dp//4)
                if op.size==8: bit|=bit<<1
                if op.access&CS_AC_WRITE and not op.access&CS_AC_READ: I['wr'][k]|=bit
                elif not I['wr'][k]&bit: I['rd'][k]|=bit
        # argument pointer tracking
        if m=='mov' and ops[0].type==X86_OP_REG and ops[0].reg in REG:
            q=ops[1]
            if q.type==X86_OP_MEM and q.mem.base==X86_REG_EBP and q.mem.index==0 and 8<=q.mem.disp<24: track[ops[0].reg]=(q.mem.disp-8)//4
            elif q.type==X86_OP_REG and q.reg in track: track[ops[0].reg]=track[q.reg]
            else: track.pop(ops[0].reg,None)
        elif ops and ops[0].type==X86_OP_REG and ops[0].access&CS_AC_WRITE: track.pop(ops[0].reg,None)
        if noframe:
            if m=='push': sd+=4
            elif m=='pop': sd-=4
            elif m in('sub','add') and ops[0].type==X86_OP_REG and ops[0].reg==X86_REG_ESP and ops[1].type==X86_OP_IMM: sd+=ops[1].imm if m=='sub' else -ops[1].imm
        if m=='call':
            for r in(X86_REG_EAX,X86_REG_ECX,X86_REG_EDX): track.pop(r,None)
            t=ops[0].imm&0xffffffff if ops[0].type==X86_OP_IMM else None
            mask=0
            for w in stk:
                if w<16: mask|=1<<w
            fr=0
            for y in ins[ix+1:ix+5]:
                if y.mnemonic in('fstp','fst','fistp','fld','fmul','fadd','fxch','fchs','fabs','fcompp','fucompp','fsub','fdiv','fmulp','fucompi','fnstcw'):
                    fr=y.mnemonic in('fstp','fst','fistp','fmul','fadd','fxch','fchs','fabs','fcompp','fucompp','fsub','fdiv','fmulp','fucompi'); break
                if y.mnemonic=='call' or y.mnemonic[0]=='j' or y.mnemonic=='ret': break
            sub4=0
            if ix+1<len(ins) and ins[ix+1].mnemonic=='sub' and ins[ix+1].op_str=='esp, 4': sub4=1
            I['sites'][x.address+x.size]=(t,mask,int(fr),sub4); stk={}
            if t is None: I['ind']+=1
            if t==x.address+x.size: del I['sites'][x.address+x.size]
        if m[0]=='j':
            if ops[0].type==X86_OP_IMM:
                t=ops[0].imm&0xffffffff
                if a<=t<end: I['bb'].add(t)
                else: I['tail'].add(t)
                if m!='jmp': I['bb'].add(x.address+x.size)
            elif ops[0].type==X86_OP_MEM and ops[0].mem.index and ops[0].mem.scale==4: jt.append(ops[0].mem.disp&0xffffffff)
            else: I['tail'].add(0)
        if m=='ret': 
            I['bb'].add(x.address+x.size)
            if ops: I['ret']=ops[0].imm
        if m in('fld','fldz','fld1','fchs','fabs'): prevf=True
        elif m in('fstp','fistp'): prevf=False
        elif m=='ret' and prevf: I['fr']=1
        elif m=='call': prevf=False
        # small changes for judging the inputs
        e=x.encoding if hasattr(x,'encoding') else None; off=x.address-a; b=bytearray(x.bytes)
        def add(bb): I['mut'].append((off,bytes(bb)))
        if m[0]=='j' and m!='jmp' and len(b)>=2:
            k=1 if b[0]==0x0f else 0; c=bytearray(b); c[k]^=1; add(c); cc=b[k]&15
            if cc in(2,3,6,7,12,13,14,15): c=bytearray(b); c[k]^=4 if cc<8 else 2; add(c); c=bytearray(b); c[k]=(b[k]&0xf0)|{2:12,3:13,6:14,7:15,12:2,13:3,14:6,15:7}[cc]; add(c)
        elif (m.startswith('set') or m.startswith('cmov')) and b[0]==0x0f: 
            cc=b[1]&15; c=bytearray(b); c[1]^=1; add(c)
            if cc in(2,3,6,7,12,13,14,15): c=bytearray(b); c[1]^=4 if cc<8 else 2; add(c)
        elif b[0]==0x0f and b[1] in(0xb6,0xb7,0xbe,0xbf): c=bytearray(b); c[1]^=8; add(c)
        elif m in('add','sub') and b[0] in(1,3,0x29,0x2b) and not any(o.type==X86_OP_REG and o.reg==X86_REG_ESP for o in ops): c=bytearray(b); c[0]^=0x28; add(c)
        elif m in('addss','mulss','subss','divss','addsd','mulsd','subsd'): 
            i=[k for k in range(len(b)-1) if b[k]==0x0f][0]+1; c=bytearray(b); c[i]={0x58:0x5c,0x5c:0x58,0x59:0x58,0x5e:0x59}[b[i]]; add(c)
        try:
            do,ds,io,isz=x.disp_offset,x.disp_size,x.imm_offset,x.imm_size
        except AttributeError: do=ds=io=isz=0
        bsp=any(o.type==X86_OP_MEM and o.mem.base in(X86_REG_ESP,X86_REG_EBP,0) for o in ops)
        if m not in('nop','call') and m[0]!='j' and do and ds in(1,4) and not bsp: c=bytearray(b); c[do]^=4; add(c)
        if io and isz in(1,4) and m not in('call','ret','enter') and m[0]!='j' and not(ops and ops[0].type==X86_OP_REG and ops[0].reg in(X86_REG_ESP,X86_REG_EBP)):
            v=int.from_bytes(b[io:io+isz],'little')
            if not(isz==4 and LO<=v<HI): c=bytearray(b); c[io]=(c[io]+1)&255; add(c)
    for t in jt:
        if not(LO<=t<0x514000): continue
        for k in range(600):
            v=struct.unpack_from('<I',real,t-LO+4*k)[0]
            if not a<=v<end: break
            I['bb'].add(v)
    I['cov']=covered; I['bb']={b for b in I['bb'] if b in starts}
    # alignment padding after the last return is no block
    tail=[]
    for x in reversed(ins):
        if x.mnemonic in('nop','int3','hlt') or x.op_str in('eax, eax','esi, [esi]','edi, [edi]') and x.mnemonic=='xchg': tail.append(x.address)
        else: break
    I['bb']-=set(tail)|{b for b in I['bb'] if all(y.mnemonic=='nop' for y in ins if b<=y.address<b+1)}
    I['jt']=len(jt); return a,I
if __name__=='__main__':
    t0=time.time()
    with Pool(12) as p: INF=dict(p.imap_unordered(ana,A,64))
    # ordinary functions become traps; inline/template code (weak) and thunks for the code address stay
    keep=0; fill=bytearray(img)
    for a in range(T[1]-LO,0x446880-LO): fill[a]=0xCC
    for a in A:
        if a in W or any('get_pc_thunk' in n for n in F[a]): fill[a-LO:NEXT[a]-LO]=real[a-LO:NEXT[a]-LO]; keep+=1
    open(OUT+'/image.bin','wb').write(fill); open(OUT+'/real.bin','wb').write(real)
    open(OUT+'/starts.bin','wb').write(struct.pack('<%dI'%(len(A)+1),*A,NEXT[A[-1]]))
    # float results: majority of the call sites, else own code
    ext_={struct.unpack_from('<IBBHI',d,so+12*i)[4] for i in range(ns) if (d[so+12*i+4]&0xf)==0xf}
    for a in A:
        if a in ext_: INF[a]['reg']=0; INF[a]['xmmin']=0
    votes=collections.defaultdict(lambda:[0,0]); pop=collections.Counter()
    for a,i in INF.items():
        for r,(t,m,f,s4) in i['sites'].items():
            if t: votes[t][f]+=1; pop[t]+=s4
    pickle.dump(dict(F=F,W=W,D=D,NEXT=NEXT,INF=INF,stubs=stubs,ext=ext,votes=dict(votes),pop=dict(pop)),open(OUT+'/info.pkl','wb'),4)
    print('functions',len(A),'weak',len(W),'kept',keep,'weak bytes',sum(NEXT[a]-a for a in W),'stubs',len(stubs),'ext',len(ext),'sec',round(time.time()-t0,1))
    print('register args',sum(1 for i in INF.values() if i['reg']),'xmm args',sum(1 for i in INF.values() if i['xmmin'])); print('undecoded functions',sum(1 for a in A if INF[a]['cov']!=NEXT[a]-a),'float',sum(i['fr'] for i in INF.values()),'mutants',sum(len(i['mut']) for i in INF.values()))
