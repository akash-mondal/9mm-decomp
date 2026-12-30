# retuse.py: do callers use the result of a function? -> /dev/shm/9mm/t/retuse.json {addr:[uses eax,uses al only,uses edx,calls]}
import t9,json,capstone,collections
from capstone.x86 import *
from multiprocessing import Pool
I=t9.info(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
E32={X86_REG_EAX,X86_REG_AX}; 
def f(a):
    out=[]; s=I['INF'][a]['sites']; ins=list(md.disasm(I['real'][a-0x1000:I['NEXT'][a]-0x1000],a)); ix={x.address:i for i,x in enumerate(ins)}
    for r,(t,m,fr,s4) in s.items():
        if not t or r not in ix: continue
        u=0; ed=0; dead=False
        for x in ins[ix[r]:ix[r]+14]:
            if x.mnemonic in('nop','leave'): continue
            if x.mnemonic=='ret' or x.mnemonic.startswith('j') or x.mnemonic=='call': break
            rd,wr=x.regs_access()
            if x.mnemonic=='xor' and x.operands[0].type==X86_OP_REG and x.operands[1].type==X86_OP_REG and x.operands[0].reg==x.operands[1].reg: rd=[]
            if not dead:
                if X86_REG_EAX in rd or X86_REG_AX in rd: u=1
                elif X86_REG_AL in rd and not u: u=2
                if u: break
            if X86_REG_EAX in wr or X86_REG_AL in wr: dead=True; break
        out.append((t,u))
    return out
if __name__=='__main__':
    C=collections.defaultdict(lambda:[0,0,0])
    with Pool(6) as p:
        for o in p.imap_unordered(f,I['A'],64):
            for t,u in o: C[t][2]+=1; C[t][0]+=u==1; C[t][1]+=u==2
    json.dump(C,open(t9.O+'/retuse.json','w')); print(len(C),sum(1 for v in C.values() if v[0]),sum(1 for v in C.values() if v[1] and not v[0]))
