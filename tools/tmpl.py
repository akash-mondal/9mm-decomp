"""tmpl.py [all|FILE.pkl]: the library templates (std, __gnu_cxx, boost) of the original, made from nothing but their symbols.
For every original file: small callers for each library function that it holds or calls (two per function, so they stay out of line like in the original),
compiled with the switches of that file and compared with the machine code.  Result: notes/std_same.json {address: ["std", unit, start]} and the
callers in notes/templates/UNIT.cpp.  A full run is always from the headers as they are now; what is no longer identical disappears from the list.
  tmpl.py            all functions, 4 processes
  tmpl.py -v ...     also what differs"""

import sys,os,re,json,pickle,subprocess,shutil,collections,bisect
import t9,m9,fast
from multiprocessing import Pool
HERE=os.path.dirname(os.path.abspath(__file__)); I=t9.info(); R=m9.R
LIB=re.compile(r'__ZN?K?S[tabsiod]|__ZNK?S[tabsiod]|__ZN?K?9__gnu_cxx|__ZNK?5boost|__ZN?K?5boost')
def flags(i,stl,cinc=None,boost=None):
    b=boost or R+'/libs/boost-1.40.0/boost_1_40_0'
    return ['-quiet',*m9.FL,'-fno-access-control','-nostdinc','-isystem',m9.G+'/include',*sum((['-isystem',s] for s in stl),[]),'-isystem',cinc or R+'/stl/cinclude','-isystem',b,'-I'+i]
FAKE={}
_res=t9.resolve
def resolve_(n):
    r=_res(n)
    return r if r is not None else FAKE.setdefault(n,0x0E000000+16*len(FAKE))
t9.resolve=resolve_
STL0=[R+'/stl/include',R+'/stl/include/i386-apple-darwin11']
def build(name,stl,inc=None,boost=None):
    d=f'/dev/shm/9mm/tmpl/{name}'; shutil.rmtree(d,ignore_errors=True); os.makedirs(d); i=d+'/i'; shutil.copytree(m9.tree(inc or R+'/src/include'),i)
    A=flags(i,stl or STL0,None,boost); P=[]
    for k in fast.OPT:
        os.mkdir(d+'/'+k); open(d+'/'+k+'/h.h','w').write(m9.PRE+'#include "all.h"\n#include "functions.h"\n#include "globals.h"\n#include <new>\n#include <algorithm>\n#include <deque>\n#include <list>\n#include <set>\n#include <map>\n#include <sstream>\n#include <queue>\n')
        P.append(subprocess.Popen(['setarch','i686','-R',m9.G+'/cc1plus',*A,*fast.OPT[k],d+'/'+k+'/h.h','--output-pch='+d+'/'+k+'/h.h.gch','-o',d+'/x'+k],stderr=subprocess.PIPE,text=True))
    for p in P:
        e=p.communicate()[1]
        if p.returncode: print(e[:3000]); raise SystemExit('failed')
    json.dump(A,open(d+'/args','w'))
def split(s,sep=','):
    o=[]; d=0; c=''; i=0
    while i<len(s):
        ch=s[i]
        if ch in '<([': d+=1
        if ch in '>)]' and not s[max(0,i-1):i+1]=='->' : d-=1
        if d==0 and s.startswith(sep,i): o.append(c); c=''; i+=len(sep); continue
        c+=ch; i+=1
    return [x.strip() for x in o+[c]] if (o or c.strip()) else []
_D={}
def demangle(L):
    L=[x for x in L if x not in _D]
    if L:
        r=subprocess.run(['llvm-cxxfilt-18'],input='\n'.join(x[1:] for x in L),capture_output=True,text=True).stdout.split('\n')
        for a,b in zip(L,r): _D[a]=re.sub(r'(?<!operator)>(?=>)','> ',b)
def parse(n):
    """symbol -> (class or '', name, params, const)"""
    demangle([n]); s=_D[n]
    if s.startswith('_Z') or 'anonymous' in s or 'thunk' in s or '{' in s: return None
    k=0; const=s.endswith(' const')
    if const: s=s[:-6]
    if not s.endswith(')'): return None
    d=0
    for i in range(len(s)-1,-1,-1):
        d+=(s[i]==')')-(s[i]=='(')
        if d==0: break
    P=split(s[i+1:-1]); h=s[:i]
    if P==['void']: P=[]
    # return type in front: last blank at depth 0 (not inside operator names)
    m=re.search(r'(^|::)(operator.*)$',h) ; tail=''
    if m and not re.search(r'[\w]',h[m.start(2)+8:m.start(2)+9] or ' ') or m and re.match(r'operator (new|delete)',m[2]): tail=m[2]; h=h[:m.start(2)]
    d=0; cut=0
    for j,c in enumerate(h):
        if c in '<(': d+=1
        elif c in '>)': d-=1
        elif c==' ' and d==0: cut=j+1
    h=h[cut:]+tail; q=split(h[:len(h)-len(tail)],'::')
    if tail: q=[x for x in q if x]+[tail]
    cls='::'.join(q[:-1]); return cls,q[-1],P,const
def isclass(c): return '<' in c or c in('std::string',) or c.split('::')[-1][:1]=='_'
def strip(p):
    p=p.strip(); return p[:-1].strip() if p.endswith('&') else p
def use(n,k):
    r=parse(n)
    if not r: return None
    cls,nm,P,const=r; f=f'op3_use{k}'; a=[]; c=[]
    for i,p in enumerate(P):
        if p=='...': return None
        a.append(f'op3_t<{strip(p)} >::t *a{i}'); c.append(f'*a{i}')
    base=re.sub(r'<.*','',cls.split('::')[-1]) if cls else ''
    if '<' in cls and not cls.endswith('>'): base=split(cls,'::')[-1]
    if not cls or not isclass(cls) and re.fullmatch(r'(\w+::)*\w+',cls) and cls in('std','__gnu_cxx','boost') : call=f'{cls}::{nm}({", ".join(c)})' if cls else None
    else:
        last=split(cls,'::')[-1]; base=re.sub(r'<.*','',last)
        if nm==base or re.sub(r'<.*','',nm)==base:
            if re.search(r'C2E',n): 
                L=[f'struct op3_d{k} : {cls} {{ op3_d{k}({", ".join(a)}) : {base if False else "op3_t<"+cls+" >::t"}({", ".join(c)}) {{}} }};']
                return f'typedef {cls} op3_b{k}; struct op3_d{k} : op3_b{k} {{ op3_d{k}({", ".join(a)}); int op3_x; }}; op3_d{k}::op3_d{k}({", ".join(a)}) : op3_b{k}({", ".join(c)}) {{}}\n'
            return f'void {f}({", ".join(["void *o"]+a)}) {{ ::new (o) op3_t<{cls} >::t({", ".join(c)}); }}\n'
        if nm=='~'+base: return f'typedef {cls} op3_c{k}; void {f}(op3_c{k} *o) {{ o->~{base}(); }}\n'
        a.insert(0,f'op3_t<{cls} >::t {"const " if const else ""}*o'); call=f'o->{nm}({", ".join(c)})'
        if nm.startswith('~'): return None
    if call is None: return None
    return f'void {f}({", ".join(a)}) {{ {call}; }}\n'
PRO='template<class T> struct op3_t { typedef T t; };\n'
STUBS={v:k for k,v in I['stubs'].items()} if I['stubs'] and isinstance(next(iter(I['stubs'].values())),int) else dict(I['stubs'])
def callees(a):
    o=[]
    for i in m9.md.disasm(m9.image(a,I['NEXT'][a]-a),a):
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'):
            t=int(i.op_str,16); n=I['F'].get(t)
            if n: o.append((t,n[0]))
            elif t in STUBS and isinstance(STUBS[t],str): o.append((I['N2A'].get(STUBS[t]),STUBS[t]))
            elif t in I['A2S']: o.append((I['N2A'].get(I['A2S'][t]),I['A2S'][t]))
    return [x for x in dict.fromkeys(o) if x[0]!=a]
def asm_(s,text,k='n',start=0):
    """like Fast.asm, but an error in a header is given to the line of our text that caused it"""
    s.n+=1; p=s.w+'/x'; open(p+'.cpp','w').write(m9.conv(text))
    try: r=subprocess.run(['setarch','i686','-R',m9.G+'/cc1plus',*s.A,*fast.OPT[k],*s.X,'-include',s.d+'/'+k+'/h.h',p+'.cpp','-o',p+'.s'],capture_output=True,text=True,timeout=100,env={'PATH':'/usr/bin:/bin','PEEP_START':str(start)})
    except subprocess.TimeoutExpired: return 'took too long',None
    if r.returncode:
        o=[]; at=None
        for l in r.stderr.splitlines():
            m=re.match(r'\S*x\.cpp:(\d+): (.*)',l)
            if m and 'instantiated from' in m[2]: at=m[1]
            elif m and ('error' in m[2] or 'sorry' in m[2]): o.append(m[1]+': '+m[2]); at=None
            elif ' error: ' in l: o.append((at or '?')+': error: '+l.split(' error: ')[1])
        return '\n'.join(o) or 'crash '+r.stderr[-300:],None
    x=open(p+'.s').read(); x=re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',x)); return None,x
def score(z,text,A,top=5):
    """like Fast.score, with the start state as fourth value"""
    o=z.score1(text,A)
    if isinstance(o,str): return o
    o={a:(*r[:3],0) for a,r in o.items()}
    for st in range(1,top+1):
        L=[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and any(len(x)==len(y) and [fast.RG(v) for v in x]==[fast.RG(v) for v in y] for _,x,y in r[2])]
        if not L: break
        for a,r in z.score1(text,L,st).items():
            if r[:2]>o[a][:2]: o[a]=(*r[:3],st)
    return o
_F={}
def F(name):
    if name not in _F:
        z=object.__new__(fast.Fast); import tempfile
        z.d=f'/dev/shm/9mm/tmpl/{name}'; z.A=json.load(open(z.d+'/args')); os.makedirs('/dev/shm/9mm/t',exist_ok=True); z.w=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); z.n=0; z.I=I; z.c={}; z.X=[]; import types; z.asm=types.MethodType(asm_,z); _F[name]=z
    return _F[name]
def summary(o):
    z=lambda a:I['NEXT'][a]-a; c=collections.Counter(); b=collections.Counter()
    for a,r in o.items():
        k='identical' if r[0] else 'no text' if r[1]==-2 else 'compile error' if r[1]==-1 else 'not emitted' if isinstance(r[2],str) else '>=.9' if r[1]>=.9 else '>=.6' if r[1]>=.6 else '<.6'
        c[k]+=1; b[k]+=z(a)
    for k in c: print(f'{k:15}{c[k]:6}{b[k]:9} B')
U=json.load(open(R+'/notes/tu.json')); ST=[u['start'] for u in U]
def groups(L,mx=30):
    g=collections.defaultdict(list)
    for a in sorted(L): g[(bisect.bisect_right(ST,a)-1,fast.okey(a))].append(a)
    return [v[i:i+mx] for v in g.values() for i in range(0,len(v),mx)]
def group(q):
    try: return group_(q)
    except Exception as e: return [(a,(False,-1.0,'bug '+repr(e)[:200],'')) for a in q[1]]
def group_(q):
    name,A=q; z=F(name); use_={}; k=0; done={}
    def add(n,who):
        nonlocal k
        if n in done: return
        x=use(n,k); k+=1; done[n]=x and x.replace('\n',' ')+'\n'
    for a in A:
        for n in I['F'][a]: add(n,a)
    for a in A:
        for t,n in callees(a):
            if LIB.match(n): add(n,a)
    # what an original function calls once or more is called from here once again: it stays out of line
    L=[x for x in done.values() if x]; L=L+[re.sub(r'\bop3_(use|d|b|c)(\d+)',lambda m:f'op3_{m[1]}{int(m[2])+5000}',x) for x in L]; err={}
    for _ in range(25):
        t=PRO+''.join(L)
        try: r=score(z,t,A)
        except Exception as e: r='bug '+repr(e)[:200]
        if not isinstance(r,str): break
        bad={int(m[1]):m[2] for m in re.finditer(r'(?m)^(\d+): (?:error|sorry)[^\n]*?:? (.*)$',r)}; bad={b:v for b,v in bad.items() if 2<=b<=len(L)+1}
        if not bad: break
        for b,v in bad.items(): err[L[b-2]]=v
        L=[x for i,x in enumerate(L) if i+2 not in bad]
    if isinstance(r,str): return [(a,(False,-1.0,r,'')) for a in A]
    o=[]
    for a in A:
        x=r[a]
        if not x[0] and isinstance(x[2],str):
            e=[err[y] for n in I['F'][a] for y in [done.get(n)] if y in err]
            if e: x=(False,-1.0,e[0])
            elif not any(done.get(n) for n in I['F'][a]): x=(False,-2.0,'no text')
        o.append((a,(*x[:3],t if x[0] else '',x[3] if len(x)>3 else 0)))
    return o
def pad(p): return ''.join(f'extern int op3_p{i};' for i in range(p))
def body(A,copies):
    use_={}; k=0
    N=[n for a in A for n in I['F'][a]]+[n for a in A for t,n in callees(a) if LIB.match(n)]
    L=[]
    for n in dict.fromkeys(N):
        x=use(n,k); k+=1
        if x: L.append(x.replace('\n',' ')+'\n')
    return [x if not c else re.sub(r'\bop3_(use|d|b|c)(\d+)',lambda m:f'op3_{m[1]}{int(m[2])+5000*c}',x) for c in range(copies) for x in L]
def good(z,L,A):
    for _ in range(25):
        t=PRO+''.join(L); r=z.score1(t,A,0)
        if not isinstance(r,str): return L
        bad={int(m[1])-2 for m in re.finditer(r'(?m)^(\d+): ',r)}; bad={b for b in bad if 0<=b<len(L)}
        if not bad: return None
        L=[x for i,x in enumerate(L) if i not in bad]

def again(q):
    """one compilation with a found start state (declarations before the text, first scratch register, copies of the callers)"""
    name,(A,p,s_,c)=q; z=F(name); L=good(z,body(A,c),A)
    if L is None: return []
    t=pad(p)+PRO+''.join(L); r=z.score1(t,A,s_)
    return [] if isinstance(r,str) else [(a,(*r[a][:3],t,s_)) for a in A if r[a][0]]
RX=r'^__ZN?K?S|^__ZNK?S|^__ZNK?9__gnu_cxx|^__ZNK?5boost'
def main():
    v='-v' in sys.argv; name='all'; build(name,STL0)
    # destructors that the original classes did not write out (HEADER_IMPLICIT) or have as {} in the class: the compiler makes them, no .cpp of ours does
    own=set()
    for d,_,fs in os.walk(R+'/src/include'):
        for f in fs:
            for m in re.finditer(r'(?m)^[^\n]*(?:HEADER_IMPLICIT|HEADER_EMPTY_BODY)[^\n]*// (?:slot \S+ )?0x([0-9a-f]+)',open(d+'/'+f,encoding='latin-1').read()): own.add(int(m[1],16))
    L=[a for a,x in I['F'].items() if a in own or any(re.search(RX,y) for y in x)]; demangle([y for a in L for y in I['F'][a]]); o={}
    try: ST_=json.load(open(R+'/notes/std_state.json'))
    except OSError: ST_=[]
    demangle([y for g in ST_ for a in g[0] for y in I['F'][a]])
    with Pool(4) as p:
        for x in p.imap_unordered(group,[(name,g) for g in groups(L)]): o.update(x)
        for x in p.imap_unordered(again,[(name,g) for g in ST_]):
            for a,r in x:
                if not o[a][0]: o[a]=r
    summary(o); D=R+'/notes/templates'; os.makedirs(D,exist_ok=True); N={u['start']:u['name'] for u in U}; T_=collections.defaultdict(dict); same={}
    for a,r in sorted(o.items()):
        if not r[0]: continue
        u=ST[bisect.bisect_right(ST,a)-1]; n=(re.sub(r'\W+','_',N[u].split('/')[-1]).strip('_')[:60] or 'file')+f'_{u:x}.cpp'; s0=r[4] if len(r)>4 else 0
        T_[n].setdefault((r[3],s0),[]).append(a); same[a]=['std','templates/'+n,s0]
    for n,x in T_.items(): open(D+'/'+n,'w').write(''.join(f'// {" ".join(hex(a)[2:] for a in A)}  start {s0}\n{t}\n' for (t,s0),A in x.items()))
    P=R+'/notes/std_same.json'; json.dump(same,open(P+'.new','w'),indent=0); os.replace(P+'.new',P); print('identical',len(same),sum(I['NEXT'][a]-a for a in same),'B')
    if v:
        for a,r in sorted(o.items()):
            if not r[0]: print(f'{a:x} {r[1]:.2f} {I["NEXT"][a]-a:5} {_D.get(I["F"][a][0],"")[:150]} | {str(r[2])[:160] if isinstance(r[2],str) else ""}')
    pickle.dump({a:r[:3] for a,r in o.items()},open('/dev/shm/9mm/tmpl/last.pkl','wb'))
if __name__=='__main__': main()
