"""inl.py [apply]: the symbol table says which functions the original had in its headers (weak symbols). Marks exactly these declarations HEADER_INLINE;
that decides which file holds a virtual table (key function), and so how constructors and destructors address it."""
import sys,os,re,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,tu,nine as g
def run(ap,INC=t9.R+'/src/include'):
    weak=set(); strong=set()
    for t,sec,desc,v,n in tu.symbols():
        if t in(14,15,30,31) and sec==1: (weak if desc&0x80 else strong).add(v)
    c=collections.Counter(); ex=collections.defaultdict(list); ch=0
    for r,_,F in os.walk(INC):
        for f in F:
            if not f.endswith('.h') or f in('functions.h','globals.h','all.h'): continue
            p=r+'/'+f; L=open(p,errors='replace').read().split('\n'); o=[]
            for l in L:
                m=re.match(r'^(\s+)(.*\S)\s*//\s*(?:slot \+0x[0-9a-f]+\s+)?(0x[0-9a-f]{4,8})\b',l)
                if m and '(' in m[2] and not m[2].startswith(('//','typedef')):
                    a=int(m[3],16); h='HEADER_INLINE' in m[2]; st=m[2]
                    if a in weak and not h and '{' not in st and not re.match(r'(inline|template)\b',st):
                        if '= 0' in st: c['pure but weak']+=1
                        else:
                            c['weak, not marked']+=1; ex['w'].append((f,l.strip()[:110]))
                            l=m[1]+'HEADER_INLINE '+l[len(m[1]):]
                    elif a in strong and h: c['strong, marked inline']+=1; ex['s'].append((f,l.strip()[:110])); l=l.replace('HEADER_INLINE ','',1) if '{' not in st else l
                    elif a in strong and '{' in st: c['strong, body in the header']+=1; ex['b'].append((f,l.strip()[:110]))
                    else: c['right']+=1
                o.append(l)
            if o!=L:
                ch+=1
                if ap: open(p+'.tmp','w').write('\n'.join(o)); os.rename(p+'.tmp',p)
    print(c,ch,'headers'); [print(k,*x[::max(1,len(x)//6)][:7],sep='\n   ') for k,x in ex.items()]
if __name__=='__main__': run('apply' in sys.argv,*sys.argv[2:3])
