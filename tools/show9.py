import sys; sys.path.insert(0,'~/9mm-private/tools'); import t9
from capstone import *
I=t9.info(); a=I['N2A'].get(sys.argv[1]) or int(sys.argv[1],16); e=I['NEXT'][a]
print(I['F'][a][0],e-a,'weak' if a in I['W'] else ''); n=0
for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(I['real'][a-0x1000:e-0x1000],a):
    t=''
    if x.mnemonic in('call','jmp') and x.op_str.startswith('0x'): v=int(x.op_str,16); t=(I['F'].get(v) or [I['stubs'].get(v,'')])[0]+(' W' if v in I['W'] else '')
    print('%x %s %s ; %s'%(x.address,x.mnemonic,x.op_str,t)); n+=1
    if n>int(sys.argv[2]): break
