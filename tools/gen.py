"""gen.py: turns the typed Kuna drafts into C++ without any model. Knows the headers (signatures, fields, virtual tables), so that
f(this,&x) becomes this->f(x), (*o->vt->Run)(o) becomes o->Run(), operator new + constructor becomes new X(...).
  gen.py show ADDR...    candidates
Library: cands(a, draft) -> [text of the definition, ...] best guess first"""
import sys,os,re,collections,itertools
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,typed,nine as g
import tree_sitter,tree_sitter_cpp
PA=tree_sitter.Parser(tree_sitter.Language(tree_sitter_cpp.language()))
class No(Exception): pass
INC=typed.INC
class Decl: __slots__=('mods','ret','name','par','const','cls','slot','addr','raw','ns','line')
def headers():
    """{address: Decl}, {(class,slot): Decl}; the class with its namespaces comes from the braces"""
    A={}; S={}; ns=set()
    for p,_,fs in os.walk(INC):
        for f in fs:
            st=[]
            for ln,l in enumerate(open(p+'/'+f,errors='replace')):
                m=re.match(r'^\s*(.*?[)\w])\s*(?:const)?\s*(?:throw\(\))?\s*(?:= 0|\{.*\}|HEADER_EMPTY_BODY)?;?\s*// (?:slot \+(0x[0-9A-Fa-f]+))? ?(0x[0-9a-f]+)?',l)
                if m and '(' in l.split('//')[0] and (m[2] or m[3]):
                    d=decl(l.split('//')[0])
                    if d:
                        d.line=ln; d.cls='::'.join(x for x in st if x); d.slot=int(m[2],16) if m[2] else None; d.addr=int(m[3],16) if m[3] else None
                        if d.addr: A[d.addr]=d
                        if m[2]: S[d.cls,d.slot]=d
                        if '{' not in l.split('//')[0]: continue
                c=re.sub(r'__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)','',re.sub(r'"[^"]*"|//.*','',l)); i=0
                for x in re.finditer(r'(?:(?:namespace|struct|class|union|enum)\s+([\w:]+(?:<[^{;]*>)?)?[^{};()]*)?\{|\}',c):
                    if x[0]=='}':
                        if st: st.pop()
                    else: st.append((x[1] or '') if not x[0].startswith('enum') else ''); ns.add('::'.join(z for z in st if z)) if x[0].startswith('namespace') else 0
    for d in A.values(): d.ns=d.cls if d.cls in ns else ''; d.cls='' if d.cls in ns else d.cls
    return A,S
def decl(s):
    s=s.strip(); d=Decl(); d.raw=s
    m=re.match(r'((?:(?:virtual|static|inline|extern|explicit|HEADER_INLINE|FORCE_INLINE|friend|template ?<>)\s+)*)',s); d.mods=m[1]; s=s[m.end():]
    m=re.match(r'(.*?)(operator\s*(?:\(\)|\[\]|[^\w\s(]+|\w[\w:<> ]*[*&]*)|~?[A-Za-z_]\w*)\s*\(',s)
    if not m: return None
    # the parameter list starts at the first ( after a name, outside <>
    d.ret=m[1].strip(); d.name=m[2].strip(); i=m.end(); k=1; j=i
    while j<len(s) and k: k+=(s[j]=='(')-(s[j]==')'); j+=1
    if d.ret.count('<')!=d.ret.count('>'): return None
    d.par=[re.sub(r'\s*=[^=].*$','',x).strip() for x in split(s[i:j-1])]; d.const=s[j:].lstrip().startswith('const'); return d
def split(s):
    o=[]; k=0; c=''
    for x in s:
        k+=(x in '<([')-(x in '>)]')
        if x==',' and k==0: o.append(c.strip()); c=''
        else: c+=x
    if c.strip(): o.append(c.strip())
    return [x for x in o if x!='void']
def sib(k,a):
    h=k.A.get(a)
    if h: return h
    if not hasattr(k,'N'):
        k.N={}
        for x,d in k.A.items():
            try: k.N.setdefault(g.dem(x),d)
            except Exception: pass
    try: return k.N.get(g.dem(a))
    except Exception: return None
def synth(k,a,head=None):
    """declaration of a free or C function from its name and signature"""
    I=t9.info(); sy=I['F'][a][0]; n=g.dem(a); d=Decl(); d.mods=''; d.slot=None; d.addr=a; d.cls=''; d.ns=''; d.const=False; d.raw=''
    if '<' in n.split('(')[0] or 'operator' in n or sy.startswith(('___tcf','__GLOBAL')): return None
    sg=k.D['sig'].get(a)
    def cpp(t):
        t=nt(t); b=base(t); b='bool' if b=='_Bool' else b if b in PR else k.D['cpp'].get(b); return b and b+(' '+'*'*t.count('*') if '*' in t else '')
    if sy.startswith('__Z'):
        q=cname(n)
        if '::' in q:
            c=q.rsplit('::',1)[0]
            if c in k.cls or c in {h.cls for h in k.A.values()}: return None
            d.ns=c
        d.name=q.split('::')[-1]; d.par=split(n[n.index('(')+1:n.rindex(')')]); d.ret=cpp(sg[0]) if sg else None
        if sy.startswith('__ZL'): d.mods='static '
        d.par=[re.sub(r'(\S) (const)([*&])',r'\1 \2 \3',x) for x in d.par]
    else:
        d.name=sy[1:]; d.mods='extern "C" '
        if not head: d.par=None; d.ret='float' if I['INF'][a].get('fr') else 'int'
        else: d.par=[x for x in (re.sub(r'\w+$','',y).strip() for y in split(head[head.index('(')+1:head.rindex(')')]))]; d.ret=head[:head.index('(')].strip().rsplit(' ',1)[0]; d.par=[cpp(x) for x in d.par]; d.ret=cpp(d.ret)
        if d.par and None in d.par: return None
    if d.ret is None: d.ret='float' if I['INF'][a].get('fr') else 'int'
    return d
SEC={'cstr':(0x446880,0x446880+190045),'const':(0x474ee0,0x474ee0+140048),'ustr':(0x4bbcbc,0x4bbcbc+1719)}
import struct,m9
def cstr(v):
    a,z=SEC['cstr']
    if not a<=v<z or v>a and m9.image(v-1,1)!=b'\0': return None
    b=m9.image(v,3000).split(b'\0')[0]
    if any(c<9 or 13<c<32 or c>126 for c in b): return None
    return '"'+b.decode().replace('\\','\\\\').replace('"','\\"').replace('\n','\\n').replace('\t','\\t').replace('\r','\\r')+'"'
def wstr(v):
    a,z=SEC['const']
    if not a<=v<z and not SEC['ustr'][0]<=v<SEC['ustr'][1]: return None
    o=''
    for i in range(200):
        c=struct.unpack('<I',m9.image(v+4*i,4))[0]
        if c==0: return 'L"'+o+'"' if o else None
        if not 32<=c<127 or c in(34,92): return None
        o+=chr(c)
def flit(x,dbl=False):
    if dbl: r=repr(x)
    else: r=next(('%.*g'%(p,x) for p in range(1,10) if struct.pack('<f',float('%.*g'%(p,x)))==struct.pack('<f',x)),repr(x))
    if 'inf' in r or 'nan' in r: return None
    if '.' not in r and 'e' not in r: r+='.0'
    return r if dbl else r+'f'
class K: pass
_K=[0,None]
def know():
    D=typed.data(); at=D['at']
    if _K[0]!=at:
        k=K(); k.D=D; k.A,k.S=headers(); k.F={}; k.V={}; k.cls=set(D['cpp'].values()); _K[:]=[at,k]
    return _K[1]
PR={'void','_Bool','char','signed char','unsigned char','short','unsigned short','int','unsigned int','long long','unsigned long long','float','double','long double'}
def nt(t):
    t=re.sub(r'\b(struct|const|volatile)\b','',t).replace('*',' * '); t=re.sub(r'\bbool\b','_Bool',t); return ' '.join(t.split()).replace('* *','**').replace('* *','**')
def base(t): return t.rstrip('* ').strip()
def isp(t): return bool(t) and t.endswith('*')
def deref(t): return t[:-1].strip() if isp(t) else None
def fields(k,s):
    if s in k.F: return k.F[s]
    o={}; d=k.D['def'].get(s)
    if d:
        b=d[1]; b=b[b.index('{')+1:b.rindex('}')]
        for x in b.split(';'):
            m=re.match(r'\s*(.*?[\s*])(\w+)((?:\[\d+\])*)$',x)
            if m: o[m[2]]=(nt(m[1]),m[3])
    k.F[s]=o; return o
def vtbl(k,s):
    if s in k.V: return k.V[s]
    o={}; d=k.D['vt'].get(s)
    if d:
        for i,x in enumerate(re.findall(r'([^;{]*?)\(\*(\w+)\)\((.*?)\);',d)): o[x[1]]=(nt(x[0]),i*4,[nt(re.sub(r'\w+$','',y)) if not y.endswith('*') else nt(y) for y in split(x[2])])
    k.V[s]=o; return o
def cname(n):
    """name without template arguments and parameters"""
    n=re.sub(r'\(anonymous namespace\)','anon',n); o=''; z=0
    if 'operator' in n: i=n.index('operator'); return cname(n[:i])+n[i:].split('(')[0] if not n[i:].startswith('operator()') else cname(n[:i])+'operator()'
    for c in n:
        if c=='<': z+=1
        elif c=='>': z-=1
        elif z==0:
            if c=='(': break
            o+=c
    return o.split(' ')[-1]
def guard(d):
    """without the check of the stack: the compiler writes that itself"""
    if '__stack_chk_guard' not in d: return d
    F=r'__stack_chk_fail\(\);(?:[ \t]*//[^\n]*)?'
    d=re.sub(r'\n\s*\w+ = __stack_chk_guard;','',d)
    d=re.sub(r'if \(\w+ != __stack_chk_guard\)\s*(?:\{\s*'+F+r'\s*\}|'+F+')','',d)
    d=re.sub(r'if \(\w+ == __stack_chk_guard\)\s*(return[^;]*;)\s*'+F,r'\1',d)
    d=re.sub(r'(?s)\n( *)if \(\w+ == __stack_chk_guard\)[^\n]*\{\n(.*?)\n\1\}\s*'+F,r'\n\2',d)
    return d
def commas(d):
    """(v = f(), v != 0) -> ((v = f()), v != 0): the parser wants it so"""
    if ', ' not in d and ',' not in d: return d
    st=[]; ins=[]; i=0; n=len(d); q=None
    while i<n:
        c=d[i]
        if c in '"\'':
            j=i+1
            while j<n and d[j]!=c: j+=2 if d[j]=='\\' else 1
            i=j+1; continue
        if d.startswith('//',i): i=d.find('\n',i); i=n if i<0 else i; continue
        if c in '([{': st.append([i,[i+1],bool(re.search(r'[\w\])>]$',d[i-1:i]) and not re.search(r'\b(if|while|return|switch)$',d[max(0,i-8):i])) or bool(re.search(r'\b(for)\s*$',d[max(0,i-8):i])),[]])
        elif c==',' and st: st[-1][1].append(i+1)
        elif c=='=' and st and d[i-1]==' ' and d[i+1]==' ': st[-1][3].append(i)
        elif c in ')]}' and st:
            o,P,call,E=st.pop()
            if c==')' and not call and len(P)>1 and E:
                P=P+[i+1]
                for x,y in zip(P,P[1:]):
                    if any(x<=e<y for e in E): ins+=[(x,'('),(y-1,')')]
        i+=1
    if not ins: return d
    for x,t in sorted(ins,key=lambda z:(z[0],z[1]=='('),reverse=True): d=d[:x]+t+d[x:]
    return d
class Gen:
    def __init__(s,a,draft,opt):
        s.k=know(); s.a=a; s.opt=opt; s.h=sib(s.k,a) or synth(s.k,a,draft[:draft.index('\n{')]); I=t9.info()
        if not s.h: raise No('no declaration in the headers')
        X=I['INF'][a]; s.T=collections.defaultdict(list)
        for t in {t for t,*_ in X['sites'].values() if t}|{t for t in X['tail'] if t}|{a}:
            try: s.T[cname(g.dem(t))].append(t)
            except Exception: pass
        s.cls=s.h.cls; s.cs=next((x for x,y in s.k.D['cpp'].items() if y==s.cls),None) if s.cls else None
        n=cname(g.dem(a)); p=n.split('::'); s.ctor=len(p)>1 and p[-1]==p[-2]; s.dtor=p[-1].startswith('~')
        d=re.sub(r'\bthis_','thiz_',draft); d=re.sub(r'\bthis\b','THIS' if re.search(r'[*\s]this\b',d[:d.index('\n{')]) else 'object',d); d=re.sub(r'(?m)^(.*?) // (tail-call|jump-as-call|return-dupe).*$',r'\1',d); d=re.sub(r'/\*.*?\*/','',d)
        d=re.sub(r'\bglitch::core::CMatrix4::operator','glitch::core::CMatrix4::operator',d); d=d.replace('(anonymous namespace)','anon')
        d=re.sub(r'&\{vtable\}','&dat_0',d); d=re.sub(r'\boperator new\[\]','OPNEWA',d); d=re.sub(r'\boperator new\b','OPNEW',d); d=re.sub(r'\boperator delete\[\]','OPDELA',d); d=re.sub(r'\boperator delete\b','OPDEL',d)
        d=re.sub(r'\(\w+ \*\)&([\w>.()\-]+?)->(?:gap|pad)_\w+\[\(int\)&\1->vt\[-?\d+\]\.\w+\[-?\d+\]\]',r'\1',d)
        d=re.sub(r'result->(?:px|m_\w+) = (\w+);\s*if \(\1\)\s*(?:\{\s*\1->m_refCounter = \1->m_refCounter \+ 1;\s*\}|\1->m_refCounter = \1->m_refCounter \+ 1;)',r'RETP(\1);',d)
        d='\n'.join(x if re.match(r'\s*(?!return\b|else\b)[A-Za-z_][\w:<>, ]*[ *]*\(\*+v\d+\)\([^;]*\);\s*(?://.*)?$',x) else re.sub(r'\(\*(v\d+)\)\(',r'\1(',x) for x in d.split('\n'))
        d=re.sub(r'\bSUB41\(((?:[^()]|\([^()]*\)|\((?:[^()]|\([^()]*\))*\))*),0\)',r'(bool)(\1)',d)
        i=d.index('\n{'); d=d[:i]+re.sub(r'::~(\w+)\(',r'::DTOR_\1(',d[i:])
        s.pro=set(); s.vtv=set()
        for m in list(re.finditer(r'\n\s*(\w+) = ptr_(\w+)_Singleton;\s*if \(!\*(?:ptr_\w+|\1)\)\s*(?:\{\s*)?printf\("assert %s failed\(%d\) %s\\n","0 != Singleton",[^;]*\);(?:\s*\})?',d)):
            v,c=m[1],m[2]; z=next((x for x,y in s.k.D['cpp'].items() if y.split('::')[-1]==c),None)
            if z and '(*'+v+')' in d: d=d.replace(m[0],f'\n  {v} = {c}::GetInstance();'); d=d.replace('(*'+v+')',v).replace('*'+v+';',v+';'); d=re.sub(r'\w+ \*\*'+v+';',f'{z} *{v};',d); s.T[c+'::GetInstance'].append(('gi',c,z))
        d=guard(d); d=re.sub(r'(\n\s*label_\w+:)(\s*(?://[^\n]*)?\s*\})',r'\1 ;\2',d)
        d=re.sub(r'\((\w+) != (\w+)\) \|\| \(NAN\(\1\) \|\| NAN\(\2\)\)',r'(\1 != \2)',d); d=re.sub(r'\((\w+) == (\w+)\) && \(?!NAN\(\1\) && !NAN\(\2\)\)?',r'(\1 == \2)',d)
        d=re.sub(r'(?m)^(  )[A-Za-z_][\w:<>, ]*[ *]*\(\*+(v\d+)\)\(\);[ \t]*(?://.*)?$',r'\1PFN_ \2;',d)
        i=d.index('\n{'); s.head=d[:i]; b='void f()'+commas(d[i:])
        s.b=b.encode(); r=PA.parse(s.b).root_node
        if r.has_error: raise No('draft not parsed')
        s.org={}; s.v={}; s.used=set(); s.init=[]; s.decls={}; s.pre=set()
        q=s.head[s.head.index('(' if 'operator()' not in s.head else 'operator()(')+(11 if 'operator()' in s.head else 1):s.head.rindex(')')]
        s.par=[]
        for x in split(q):
            if '(*' in x: m=re.search(r'\(\*(\w+)\)',x); s.par.append(m[1]); s.v[m[1]]='void *'; continue
            m=re.match(r'(.*?)(\w+)((?:\s*\[\d*\])*)$',x)
            if m: s.par.append(m[2]); s.v[m[2]]=nt(m[1])
        H=s.h; st='static' in H.mods; s.res='result' in s.par; P=[x for x in s.par if x!='result' and x!='THIS']
        if s.cls and not st and 'THIS' not in s.par:
            if P and P[0]=='a0': s.alias='a0'; P=P[1:]
            elif not P or P[0]!='a1' or len(P)<=len(H.par): s.alias=None
            else: raise No('signature')
        else: s.alias=None
        s.ref={}; s.pn=[]
        for i,x in enumerate(H.par):
            n=P[i] if i<len(P) else f'a{i+1}'; s.pn.append(n)
            if x.endswith('&'): s.ref[n]=x
        s.f=r.named_children[0].child_by_field_name('body')
    def tx(s,n): return s.b[n.start_byte:n.end_byte].decode()
    def cpp(s,t):
        """C type -> C++ spelling"""
        t=nt(t); b=base(t); st=t.count('*')
        if b.endswith('_vtbl'): raise No('vtable value')
        if b=='_Bool': b='bool'
        elif b not in PR:
            if b not in s.k.D['cpp']: raise No('type '+b)
            b=s.k.D['cpp'][b]
        return b+(' '+'*'*st if st else '')
    def conv(s,x,t,want):
        """expression text x of type t where want is needed"""
        if not want or not t or t==want: return x
        if want=='_Bool' or t=='_Bool' and want in PR: return x
        a,b=isp(t),isp(want)
        if not a and not b: return x
        if x in('0','0U'): return '0'
        m=re.match(r'^reinterpret_cast<(?:int|unsigned int)>\((.*)\)$',x,re.S)
        if m and bal(m[1]) and b: 
            return s.conv(m[1],s.org.get(x,'void *'),want)
        if b and base(want)=='void' : return x if a else f'reinterpret_cast<void *>({x})'
        if x=='&result' and b: y=f'reinterpret_cast<{s.cpp(want)}>({x})'; s.org[y]=t; return y
        if a and b:
            if s.derived(base(t),base(want)) and t.count('*')==1==want.count('*'): return x
            if base(t)=='void' or s.derived(base(want),base(t)): return f'static_cast<{s.cpp(want)}>({x})'
            y=f'reinterpret_cast<{s.cpp(want)}>({x})'; s.org[y]=t; return y
        return f'reinterpret_cast<{s.cpp(want)}>({x})'
    def derived(s,a,b):
        if a==b: return True
        k=s.k
        if not hasattr(k,'B'):
            k.B=collections.defaultdict(set)
            for p,_,fs in os.walk(INC):
                for f in fs:
                    for m in re.finditer(r'(?m)^\s*(?:struct|class) (\w+)[^;{:]*: ([^{;]+)\{',open(p+'/'+f,errors='replace').read()):
                        for z in split(m[2]): k.B[m[1]].add(re.sub(r'<.*','',re.sub(r'\b(public|virtual|private|protected)\b','',z)).strip().split('::')[-1])
        L=lambda x:re.sub(r'<.*','',k.D['cpp'].get(x,x)).split('::')[-1]
        q=[L(a)]; seen=set(); w=L(b)
        while q:
            x=q.pop()
            if x==w: return True
            if x not in seen: seen.add(x); q+=k.B.get(x,())
        return False
    # ---- expressions: (text, C type, precedence: 0 primary, 1 unary, 2 binary)
    def P(s,e,l=0): return f'({e[0]})' if e[2]>l else e[0]
    def amp(s,e): # address of
        if e[0].startswith('*') and e[2]==1: x=e[0][1:]; return (x[1:-1] if x[0]=='(' and x.endswith(')') and bal(x[1:-1]) else x,e[1]+' *' if e[1] and not isp(e[1]) else (e[1]+'*' if e[1] else None),1)
        if e[0].endswith('get()') and e[2]==0: return ('&'+e[0][:-5].rstrip('.'),(nt(e[1]+' *') if e[1] else None),1)
        return ('&'+s.P(e),(nt(e[1]+' *') if e[1] else None),1)
    def star(s,e):
        m=re.match(r'^reinterpret_cast<(?:unsigned )?int \*>\((.*)\.c\)$',e[0],re.S)
        if m and bal(m[1]) and 'glitch__video__SColor' in s.k.D['cpp']: return (m[1],'glitch__video__SColor',0)
        if e[0].startswith('&') and e[2]==1: x=e[0][1:]; return (x[1:-1] if x[0]=='(' and x.endswith(')') and bal(x[1:-1]) else x,deref(e[1]),0)
        return ('*'+s.P(e,1),deref(e[1]),1)
    def E(s,n):
        t=n.type; f=getattr(s,'e_'+t,None)
        if not f: raise No('node '+t)
        return f(n)
    def e_parenthesized_expression(s,n): return s.E(n.named_children[0])
    def e_condition_clause(s,n): return s.E(n.child_by_field_name('value'))
    def e_number_literal(s,n):
        x=s.tx(n); fl='.' in x or re.search(r'\d[eE][-+]?\d',x) and not x.startswith('0x')
        v=0 if fl else int(x.rstrip('uUlL'),0)
        if v>>32: return (x,'long long',0)
        if v and (c:=cstr(v)): return (c,'char *',0)
        if not fl and x.startswith('0x') and int(x.rstrip('uUlL'),16)<10: x=str(int(x.rstrip('uUlL'),16))
        return (x,'float' if fl and x[-1] in 'fF' else 'double' if fl else 'int',0)
    def e_string_literal(s,n): return (s.tx(n),'char *',0)
    e_concatenated_string=e_string_literal
    def e_char_literal(s,n): return (s.tx(n),'char',0)
    def e_true(s,n): return ('true','_Bool',0)
    def e_false(s,n): return ('false','_Bool',0)
    def e_null(s,n): return ('0','void *',0)
    def e_identifier(s,n):
        x=s.tx(n)
        if x=='result' and s.res: s.useres=True; q=s.sid(s.h.ret); return ('&result',q and q+' *',1)
        x=getattr(s,'sub',{}).get(x,x)
        if x=='THIS' or s.alias and x==s.alias: return ('this',(s.cs+' *') if s.cs else s.v.get(x),0)
        if x in s.vtv: return ('@dat',None,9)
        if x in s.v:
            s.used.add(x)
            if x in s.ref: return ('&'+x,s.v[x],1)
            return (x,s.v[x],0)
        m=re.match(r'ptr_(\w+)$',x); y=m[1] if m else x
        for a,(t,nm,ar) in s.k.D['glob'].items():
            if nm==y:
                c=s.gname(y)
                t=nt(t)
                return ('&'+c,t+' *',1) if m else (c,t+' *' if ar else t,0)
        m=re.match(r'dat_([0-9a-f]+)$',x); v=int(m[1],16) if m else 0
        if SEC['const'][0]<=v<SEC['const'][0]+140048 or SEC['ustr'][0]<=v<SEC['ustr'][1]:
            w=wstr(v)
            if w: return ('*'+w,'wchar_t',1)
            I=t9.info(); k=s.kinds(); q=k.get(v)
            if q=='float' and (z:=flit(struct.unpack('<f',m9.image(v,4))[0])): return (z,'float',1 if z[0]=='-' else 0)
            if q=='double' and (z:=flit(struct.unpack('<d',m9.image(v,8))[0],True)): return (z,'double',1 if z[0]=='-' else 0)
        if x.endswith('_vptr'): return ('@dat',None,9)
        if re.match(r'(dat|sub|off|unk|ram|loc)_[0-9a-f]+$',x): return ('@dat',None,9)
        raise No('name '+x)
    def at(s,a,n):
        """field at an offset from a pointer to an object, when the pointer is counted in bytes"""
        m=re.match(r'^reinterpret_cast<(?:int|unsigned int|char \*)>\((.*)\)$',a[0],re.S)
        x,t=(m[1],s.org.get(a[0])) if m and bal(m[1]) else (a[0],a[1]) if a[0]=='this' else (None,None)
        d=s.k.D['def'].get(base(t)) if t and t.count('*')==1 else None
        if not d or n>=d[0]: return None
        o=0; b=d[1]; b=b[b.index('{')+1:b.rindex('}')]
        for f in b.split(';'):
            q=re.match(r'\s*(.*?[\s*])(\w+)((?:\[\d+\])*)$',f)
            if not q: continue
            ty=nt(q[1]); z=4 if isp(ty) else typed.SZ.get(ty) or (s.k.D['def'][ty][0] if ty in s.k.D['def'] else 4)
            for k in re.findall(r'\d+',q[3]): z*=int(k)
            if o==n and not q[2].startswith('gap_') and q[2]!='vt':
                return ('&'+s.dot((x,t,0 if re.match(r'^\w+$',x) else 1),True)+q[2],ty+' *' if not isp(ty) else ty+'*',1)
            o+=z
        return None
    def word(s,e,i):
        """element i of an object that the draft reads as an array of 4 byte values: the field there"""
        m=re.match(r'^reinterpret_cast<((?:unsigned )?int|float) \*>\((.*)\)$',e[0],re.S)
        if not m or not bal(m[2]) or not re.fullmatch(r'\d+|0x[0-9a-f]+',i): return None
        t=s.org.get(e[0]); x=m[2]
        if not t or not isp(t) or t.count('*')!=1: return None
        return s.leaf((x,t,1 if x[0] in '&*' else 0),True,base(t),4*int(i,0))
    def leaf(s,o,ar,t,n):
        d=s.k.D['def'].get(t)
        if not d or n>=d[0]: return None
        p=0; b=d[1]; b=b[b.index('{')+1:b.rindex('}')]
        for f in b.split(';'):
            q=re.match(r'\s*(.*?[\s*])(\w+)((?:\[\d+\])*)$',f)
            if not q: continue
            ty=nt(q[1]); z=4 if isp(ty) else typed.SZ.get(ty) or (s.k.D['def'][ty][0] if ty in s.k.D['def'] else 4); one=z
            for k in re.findall(r'\d+',q[3]): z*=int(k)
            if p<=n<p+z:
                if q[2].startswith(('gap_','pad_','vt','_M_')) or q[2]=='px': return None
                x=s.dot(o,ar)+q[2]; r=n-p
                if q[3]:
                    if q[3].count('[')>1: return None
                    x+=f'[{r//one}]'; r%=one
                if ty in s.k.D['def'] and not isp(ty): return s.leaf((x,ty,0),False,ty,r)
                return (x,ty,0) if r==0 and one==4 else None
            p+=z
        return None
    def kinds(s):
        if not hasattr(s,'_kd'):
            s._kd={}; I=t9.info()
            for i in m9.md.disasm(m9.image(s.a,I['NEXT'][s.a]-s.a),s.a):
                if i.disp_size==4 and i.disp>0x400000: 
                    m=i.mnemonic; s._kd.setdefault(i.disp&0xffffffff,'float' if m.endswith('ss') or m=='cvtss2sd' else 'double' if m.endswith('sd') or m=='cvtsd2ss' else '')
        return s._kd
    def gname(s,y):
        if re.search(r'\b'+re.escape(y)+r'\b',GLT()): return y
        i=y.find('_')
        while i>0:
            c,m=y[:i],y[i+1:]
            for z in s.k.cls|{h.cls for h in s.k.A.values() if h.cls}:
                if z.split('::')[-1]==c: return z+'::'+m if z!=s.cls else m
            i=y.find('_',i+1)
        return y
    def e_qualified_identifier(s,n): raise No('function value')
    def e_field_expression(s,n):
        o=s.E(n.child_by_field_name('argument')); m=s.tx(n.child_by_field_name('field')); ar='->' in s.b[n.child_by_field_name('argument').end_byte:n.child_by_field_name('field').start_byte].decode()
        t=None if isinstance(o[1],tuple) else deref(o[1]) if ar else o[1]
        if o[0]=='@dat': raise No('unnamed data')
        if m=='vt' or m.startswith('vt_'): return ('@vt',(o,t),9)
        if m.startswith(('gap_','pad_','_')) and m[0]!='_': raise No('unknown field')
        ty=fields(s.k,t).get(m) if t else None
        z=re.match(r'(m_(?!unk_)\w+)_[0-9A-F]+$',m)
        if ty and z and z[1] in fields(s.k,t): m=z[1]
        if t and t.startswith('gameswf__array') and m in('m_unk_0','m_unk_4') and ARR(): 
            if m=='m_unk_4': return (s.dot(o,ar)+'size()','int',0)
            return ('@arr',(s.P(s.star(o) if ar else o,0) if o[0]!='this' else '(*this)',ty and ty[0]),9)
        if t in s.k.D['cpp']:
            C=s.k.D['cpp'][t]
            if m=='px' and 'intrusive_ptr' in C or m=='px' and 'shared_ptr' in C or m=='px': return (s.dot(o,ar)+'get()',ty and ty[0],0)
            if m=='_M_impl' : return ('@impl',(o,ar,t),9)
            if m=='_M_dataplus': return ('@str',(o,ar,t),9)
            if m.startswith('_M_impl__') or m.startswith('_M_'): raise No('container inside')
        if o[0]=='@str' and m=='_M_p' and 'wchar' in (o[1][2] or ''): o,ar,t=o[1]; return ('const_cast<wchar_t *>('+s.dot(o,ar)+'c_str())','wchar_t *',0)
        if o[0]=='@str' and m=='_M_p': o,ar,t=o[1]; return ('const_cast<char *>('+s.dot(o,ar)+'c_str())','char *',0)
        if o[0]=='@impl':
            o2,ar2,t2=o[1]; ty=None
            q={'_M_start':'begin()','_M_finish':'end()'}.get(m)
            if not q: raise No('container inside')
            d=s.k.D['def'].get(t2); z=re.search(r'(\w[\w ]*\**) ?\*_M_start',(s.k.D['def'].get(next(iter(x for x in re.findall(r'struct (\w+) ',d[1]) if 'impl' in x.lower()),''),(0,''))[1]) if d else '')
            return ('&*'+s.dot(o2,ar2)+q,nt(z[1]+' *') if z else None,1)
        if o[0][0]=='@': raise No('container inside')
        if s.opt.get('nothis') and o[0]=='this': x=m
        else: x=s.dot(o,ar)+m
        return (x,(ty[0]+' *' if ty[1] and not isp(ty[0]) else ty[0]+'*' if ty[1] else ty[0]) if ty else None,0)
    def dot(s,o,ar):
        if ar:
            if o[0]=='this': return '' if True else 'this->'
            if o[0].startswith('&') and o[2]==1: x=s.star(o); return s.P(x)+'.'
            return s.P(o)+'->'
        if o[0].startswith('*') and o[2]==1: return s.P(s.amp(o))+'->'
        return s.P(o)+'.'
    def e_subscript_expression(s,n):
        o=s.E(n.child_by_field_name('argument')); i=n.child_by_field_name('indices') or n.child_by_field_name('index'); i=i.named_children[0] if i.type=='subscript_argument_list' else i
        i=s.E(i)
        if o[0]=='@vt' and re.fullmatch(r'-?\d+|0x[0-9a-f]+',i[0]): return ('@vt',(o[1][0],o[1][1],int(i[0],0)*4*max(1,len(vtbl(s.k,o[1][1])))),9)
        z=s.word(o,i[0])
        if z: return z
        if o[0]=='@arr': return (o[1][0]+'['+i[0]+']',deref(o[1][1]),0)
        if o[0].startswith('&*') and o[0].endswith('.begin()') or o[0].startswith('&*') and o[0].endswith('->begin()'): return (o[0][2:-8]+'['+i[0]+']' if o[0].endswith('.begin()') else '(*'+o[0][2:-9]+')['+i[0]+']',deref(o[1]),0)
        return (s.P(o)+'['+i[0]+']',deref(o[1]),0)
    def e_pointer_expression(s,n):
        op=s.tx(n)[0]; e=s.E(n.child_by_field_name('argument'))
        if e[0]=='@arr' and op=='*': return (e[1][0]+'[0]',deref(e[1][1]),0)
        if e[0]=='@dat': return e if op=='&' else (_ for _ in ()).throw(No('unnamed data'))
        if e[2]==9: raise No('vtable value')
        if op=='&': return s.amp(e)
        z=s.word(e,'0')
        if z: return z
        return s.star(e)
    def e_unary_expression(s,n):
        op=s.tx(n)[0]; e=s.E(n.child_by_field_name('argument'))
        return (op+s.P(e,0 if op=='-' and e[0].startswith('-') else 1),'_Bool' if op=='!' else e[1],1)
    def e_update_expression(s,n):
        e=s.E(n.child_by_field_name('argument')); x=s.tx(n); o='++' if '++' in x else '--'
        return (o+s.P(e,1) if x.startswith(o) else s.P(e)+o,e[1],1)
    def e_cast_expression(s,n):
        t=nt(s.tx(n.child_by_field_name('type'))); e=s.E(n.child_by_field_name('value'))
        if '(' in t: raise No('function type')
        if e[0]=='@dat': return e
        if e[2]==9: raise No('vtable value')
        if e[1]==t: return e
        if t=='_Bool' and e[1] in('char','unsigned char','_Bool'): return (e[0],t,e[2])
        if isp(t) and isp(e[1]) and s.derived(base(e[1]),base(t)): return (e[0],t if e[0]!='this' else e[1],e[2])
        if isp(t) or isp(e[1]): return (s.conv2(e,t),t,0)
        if t=='int' and e[1] in('char','signed char','unsigned char','short','unsigned short','_Bool'): return (e[0],t,e[2])
        return (f'static_cast<{s.cpp(t)}>({e[0]})',t,0)
    def conv2(s,e,t):
        if isp(t): return s.conv(e[0],e[1],t)
        x=f'reinterpret_cast<{s.cpp(t)}>({e[0]})'; s.org[x]=e[1]; return x
        return f'reinterpret_cast<{s.cpp(t)}>({e[0]})'
    def e_binary_expression(s,n):
        a=s.E(n.child_by_field_name('left')); b=s.E(n.child_by_field_name('right')); op=s.tx(n.child_by_field_name('operator'))
        if a[0]=='@dat': return a
        if 9 in(a[2],b[2]): raise No('vtable value')
        t='_Bool' if op in('==','!=','<','>','<=','>=','&&','||') else None
        if t and isp(a[1]) and isp(b[1]) and a[1]!=b[1] and not s.derived(base(a[1]),base(b[1])) and not s.derived(base(b[1]),base(a[1])) and 'void' not in(base(a[1]),base(b[1])): b=(s.conv(b[0],b[1],a[1]),a[1],0)
        elif t and op not in('&&','||') and isp(a[1])!=isp(b[1]) and a[1] and b[1]:
            if isp(a[1]): b=(s.conv(b[0],b[1],a[1]),a[1],0)
            else: a=(s.conv(a[0],a[1],b[1]),b[1],0)
        if not t:
            if isp(a[1]) and isp(b[1]): t='int'
            elif isp(a[1]): t=a[1]
            elif isp(b[1]): t=b[1]
            elif 'double' in(a[1],b[1]): t='double'
            elif 'float' in(a[1],b[1]): t='float'
            elif 'unsigned int' in(a[1],b[1]): t='unsigned int'
            elif 'long long' in str(a[1])+str(b[1]): t='long long'
            else: t='int'
        if op=='+' and isp(a[1]) and re.fullmatch(r'0x[0-9a-f]+|\d+',b[0]) and (z:=s.at(a,int(b[0],0))): return z
        if op in('+','-') and a[0]=='this': raise No('raw offset')
        if op in FLIP and re.fullmatch(r'-?(0x)?[0-9a-f.]+[fUu]?',a[0]) and not re.fullmatch(r'-?(0x)?[0-9a-f.]+[fUu]?',b[0]): a,b,op=b,a,FLIP[op]
        if op=='>' and b[0]=='-1' and a[1] not in('float','double'): op,b='>=',('0','int',0)
        l,r=a,b
        def w(e,right):
            if e[2]<2: return e[0]
            z=LV.get(topop(e[0]),99); me=LV.get(op,99)
            return e[0] if z<me and me not in(5,6,7,8,9) or z<me and z<=2 else '('+e[0]+')' if z>me or right or me in(5,6,7,9) or z!=me else e[0]
        # sizes of vectors
        m=re.match(r'^&\*(.*(?:\.|->|^))end\(\) - &\*(.*)begin\(\)$',f'{a[0]} {op} {b[0]}')
        if m and m[1]==m[2]: return (m[1]+'size()','unsigned int',0)
        if op=='+' and re.fullmatch(r'-\d+',b[0]): return (f'{w(l,0)} - {b[0][1:]}',t,2)
        return (f'{w(l,0)} {op} {w(r,1)}',t,2)
    def e_assignment_expression(s,n):
        l=s.E(n.child_by_field_name('left')); r=s.E(n.child_by_field_name('right')); op=s.tx(n.child_by_field_name('operator'))
        if l[2]==9: raise No('@vtstore')
        if s.res and r[0]=='0' and re.fullmatch(r'\(?&?result\)?(->|\.)get\(\)',l[0]): raise No('@vtstore')
        if s.ctor and l[0].endswith('.get()') and r[0]=='0' and re.match(r'^\w+\.get',l[0]): raise No('@vtstore')
        if r[0]=='@dat' and l[0] in s.v: s.vtv.add(l[0]); raise No('@vtstore')
        if r[0]=='@dat': raise No('unnamed data')
        if r[2]==9: raise No('vtable value')
        if op=='=' and l[1]=='float' and r[1]=='int' and re.fullmatch(r'\d+|0x[0-9a-f]+U?',r[0]) and (z:=flit(struct.unpack('<f',struct.pack('<I',int(r[0].rstrip('U'),0)))[0])): r=(z,'float',0)
        return (f'{s.P(l,1)} {op} {s.conv(r[0],r[1],l[1]) if op=="=" else r[0]}',l[1],3)
    def e_conditional_expression(s,n):
        c,a,b=[s.E(n.child_by_field_name(x)) for x in('condition','consequence','alternative')]
        return (f'{s.P(c,2)} ? {s.P(a,2)} : {s.P(b,2)}',a[1] if a[0]!='0' else b[1],3)
    def e_comma_expression(s,n):
        L=[]; q=n
        while q.type=='comma_expression': L.insert(0,q.child_by_field_name('right')); q=q.child_by_field_name('left')
        L.insert(0,q); o=[]
        for x in L[:-1]:
            while x.type=='parenthesized_expression': x=x.named_children[0]
            y=s.st(x,[],0)
            if y: o.append(y[0] if isinstance(y,tuple) else y)
        e=s.E(L[-1])
        if not o: return e
        m=re.match(r'^(\w+) = ',o[-1])
        if m and len(re.findall(r'\b'+m[1]+r'\b',e[0]))==1 and (z:=re.match(m[1]+r'( (?:==|!=|<=|>=|<|>) .*)?$',e[0],re.S)) and len(o)==1:
            return (f'({o[0]}){z[1] or " != 0"}','_Bool',2)
        return ('('+', '.join(o+[e[0]])+')',e[1],0)
    def e_sizeof_expression(s,n): raise No('sizeof')
    def args(s,E_,H,skip=0):
        o=[]; P=H.par if H else []
        for i,e in enumerate(E_):
            if e[2]==9: raise No('vtable value')
            p=P[i] if i<len(P) else None
            if p is None or e[1]=='@raw': o.append(e[0]); continue
            if p.endswith('&'):
                if not isp(e[1]) and e[1] and e[0]!='0' : o.append(s.P(e,3)); continue
                w=s.sid(p[:-1]); e2=e
                q=re.match(r'^(?:reinterpret|static)_cast<[^()]*>\(&(\w+)\)$|^&(\w+)$',e[0]); v=q and (q[1] or q[2])
                if v and v in s.decls and not s.decls[v][1] and w and p.count('*')==0 and s.decls[v][0]!=w: s.decls[v]=(w,''); s.v[v]=w
                if v and v in s.decls and w and s.decls[v][0]==w: o.append(v); continue
                if w and e[1] and base(e[1])!=w and not s.derived(base(e[1]),w): e2=(f'reinterpret_cast<{re.sub("&$","*",p)}>({e[0]})',w+' *',0)
                o.append(s.star(e2)[0]); continue
            if p.endswith('*'):
                w=s.sid(p); 
                if w and e[1]: o.append(s.conv(e[0],e[1],nt(w+' *'*p.count('*')))); continue
                o.append(e[0]); continue
            if re.fullmatch(r'(?:const )?[\w:]+(<.*>)?',p) and re.sub(r'const ','',p) not in('int','unsigned int','unsigned','float','double','bool','char','unsigned char','short','unsigned short','signed char') and e[1] and not isp(e[1]):
                w=s.sid(p)
                if not w: o.append(f'static_cast<{p}>({e[0]})'); continue
            o.append(e[0])
        while o and H and len(o)>len(H.par) and H.par[-1:]!=['...']: o.pop()
        return ', '.join(o)
    def sid(s,p):
        b=typed.strip(re.sub(r'[*&]','',p)).strip(); b='_Bool' if b=='bool' else b
        if b in PR: return b
        td=TD().get(b.split('::')[-1]) if '<' not in b else None
        if td: b=typed.strip(td); b='_Bool' if b=='bool' else b
        if b in PR: return b
        z=typed.sid(b); return z if z in s.k.D['cpp'] else next((x for x,y in s.k.D['cpp'].items() if y.endswith('::'+b)),None)
    def ret(s,H): 
        r=H.ret.strip(); 
        if not r: return None
        w=s.sid(re.sub(r'\bconst\b','',r)); st=r.count('*')+r.count('&'); return nt((w or ('int' if not st else 'void'))+' '+'*'*st)
    def e_call_expression(s,n):
        f=n.child_by_field_name('function'); s.jump=not n.child_by_field_name('arguments').named_children; A=[c for c in n.child_by_field_name('arguments').named_children]
        while f.type=='parenthesized_expression': f=f.named_children[0]
        r=s.vtsub(f) or s.rawv(f)
        if f.type=='pointer_expression' and s.tx(f)[0]=='*': f=f.child_by_field_name('argument')
        if r: return s.virt(('@vt',r[0],9),'pure_%X'%r[1],[s.E(x) for x in A],r[1])
        while f.type=='parenthesized_expression': f=f.named_children[0]
        if f.type=='field_expression':
            q=s.E(f.child_by_field_name('argument')); m=s.tx(f.child_by_field_name('field'))
            if q[0]!='@vt': raise No('function pointer')
            return s.virt(q,m,[s.E(x) for x in A])
        if f.type=='identifier' and s.tx(f) in s.v:
            if s.tx(f) in getattr(s,'fp',{}): q,m,*z=s.fp[s.tx(f)]; return s.virt(q,m,[s.E(x) for x in A],*z)
            raise No('function pointer')
        if f.type not in('identifier','qualified_identifier','destructor_name','operator_name'): raise No('call of '+f.type)
        nm=s.tx(f).replace(' ','').replace('::DTOR_','::~'); E_=[s.E(x) for x in A]; return s.call(nm,E_)
    def vtsub(s,f):
        """object->vt[9], object->vt[1].name: the object and the offset"""
        while f.type in('parenthesized_expression',) or f.type=='pointer_expression' and s.tx(f)[0]=='*': f=f.named_children[0] if f.type[1]=='a' else f.child_by_field_name('argument')
        fld=None
        if f.type=='field_expression' and f.child_by_field_name('argument').type=='subscript_expression': fld=s.tx(f.child_by_field_name('field')); f=f.child_by_field_name('argument')
        if f.type!='subscript_expression': return None
        b=f.child_by_field_name('argument'); m=re.search(r'\[(0x[0-9a-f]+|\d+)\]$',s.tx(f))
        if b.type!='field_expression' or s.tx(b.child_by_field_name('field'))!='vt' or not m: return None
        o=s.E(b.child_by_field_name('argument')); k=int(m[1],0)
        if not isp(o[1]) or base(o[1]) not in s.k.D['cpp']: return None
        V=vtbl(s.k,base(o[1]))
        if fld:
            if fld not in V: return None
            k=k*(max(x[1] for x in V.values())+4)+V[fld][1]
        else: k*=4
        return (o,base(o[1])),k
    def rawv(s,f):
        """(**(T (**)(..))(*(int *)obj + N)): the object and N"""
        while f.type=='parenthesized_expression': f=f.named_children[0]
        if f.type=='pointer_expression' and s.tx(f)[0]=='*': f=f.child_by_field_name('argument')
        while f.type=='parenthesized_expression': f=f.named_children[0]
        if f.type!='cast_expression' or '(**)' not in s.tx(f.child_by_field_name('type')).replace(' ',''): return None
        f=f.child_by_field_name('value'); k=0
        while f.type=='parenthesized_expression': f=f.named_children[0]
        if f.type=='binary_expression' and s.tx(f.child_by_field_name('operator'))=='+' and f.child_by_field_name('right').type=='number_literal': k=int(s.tx(f.child_by_field_name('right')),0); f=f.child_by_field_name('left')
        while f.type in('parenthesized_expression','cast_expression'): f=f.named_children[0] if f.type[0]=='p' else f.child_by_field_name('value')
        if f.type!='pointer_expression' or s.tx(f)[0]!='*': return None
        f=f.child_by_field_name('argument')
        while f.type in('parenthesized_expression','cast_expression'):
            if f.type=='cast_expression' and '*' not in s.tx(f.child_by_field_name('type')): return None
            z=f.named_children[0] if f.type[0]=='p' else f.child_by_field_name('value')
            if f.type=='cast_expression' and base(nt(s.tx(f.child_by_field_name('type')))) in s.k.D['cpp']: break
            f=z
        o=s.E(f)
        if not isp(o[1]) or base(o[1]) not in s.k.D['cpp']: raise No('virtual call on an unknown type')
        return (o,base(o[1])),k
    def slot(s,C,k):
        q=[C]; seen=set()
        if not hasattr(s.k,'SL'):
            s.k.SL={}; s.k.BF=collections.defaultdict(list)
            for (c,n),d in s.k.S.items(): s.k.SL.setdefault((c.split('::')[-1],n),d)
            s.derived('int','char')
        while q:
            c=q.pop(0)
            if c in seen: continue
            seen.add(c); H=s.k.S.get((c,k)) or s.k.SL.get((c.split('::')[-1],k))
            if H: return H
            q+=sorted(s.k.B.get(c.split('::')[-1],()))
        return None
    def virt(s,q,m,E_,slot=None):
        if len(q[1])==3:
            o,t,k=q[1]; v=vtbl(s.k,t).get(m); slot=k+(v[1] if v else int(m[5:],16) if m.startswith('pure_') else 0); m='pure_%X'%slot; q=('@vt',(o,t),9)
        (o,t)=q[1]; v=vtbl(s.k,t).get(m)
        if not v and (slot is not None or m.startswith('pure_')):
            k=slot if slot is not None else int(m[5:],16); H=s.slot(s.k.D['cpp'].get(t,''),k)
            if not H: raise No('virtual function not known')
            v=('',k,[])
            if s.byval(H): v=('',k,[1])
        if not E_: # jump: the arguments of the caller stay where they are
            ad=(s.k.D['vta'].get(t) or {}).get(v[1]) if v else None; H=(s.k.A.get(ad) if ad else None) or s.slot(s.k.D['cpp'].get(t,''),v[1]) if v else None
            if H and H.par:
                if len(H.par)>len(s.pn): raise No('arguments of a jump')
                E_=[o]+[(n,None,0) for n in s.pn[:len(H.par)]]
                if any(x.endswith('&')!=y.endswith('&') for x,y in zip(H.par,s.h.par)): raise No('arguments of a jump')
                return (f'{s.dot(o,True)}{H.name}({", ".join(s.pn[:len(H.par)])})',s.ret(H),0)
            E_=[o]
        if not v: raise No('virtual function not known')
        ad=(s.k.D['vta'].get(t) or {}).get(v[1]); H=s.k.A.get(ad) if ad else None; C=s.k.D['cpp'].get(t)
        if not H:
            H=s.slot(C or '',v[1])
        name=H.name if H else None
        if not H: raise No('virtual function without a declaration')
        if name.startswith('~'):
            if not re.search(r'_4$',m) and v[1]%8==0 and v[1]==(H.slot or 0): return (f'{s.dot(o,True)}{name}()','void',0)
            return (f'delete {s.P(o,1)}','void',3)
        rs=v[2] and H.ret and s.byval(H)
        if rs and len(E_)>1:
            r=E_[0]; E_=E_[2:]; c=(f'{s.dot(("this",0,0) if o[0]=="this" else o,True)}{name}({s.args(E_,H)})',s.ret(H),0); return s.asg(r,c)
        return (f'{s.dot(o,True)}{name}({s.args(E_[1:],H)})',s.ret(H),0)
    def byval(s,H):
        r=H.ret
        if H.addr in t9.info()['INF'] and t9.info()['INF'][H.addr]['ret']==4 and r and r[-1] not in '*&': return True
        if r[-1:] in('*','&') or not r: return False
        w=s.sid(r); return bool(w and w not in PR and s.k.D['def'].get(w,(0,))[0] not in(1,2,4,8))
    def asg(s,r,c):
        if r[0] in('result','&result'): s.useres=False; return ('return '+c[0],None,3)
        return (f'{s.P(s.star(r),1)} = {c[0]}',c[1],3)
    LIB={'memcpy','memset','memmove','memcmp','strlen','strcmp','strcpy','strcat','strncpy','strncmp','strstr','strchr','strrchr','sprintf','printf','sscanf','snprintf','malloc','free','calloc','realloc','atoi','atof','abs','sqrtf','sinf','cosf','tanf','atan2f','acosf','asinf','floorf','ceilf','fabsf','powf','expf','logf','fmodf','sqrt','sin','cos','floor','ceil','pow','fabs','puts','exit','fopen','fclose','fread','fwrite','fseek','ftell','rand','srand','time','usleep','toupper','tolower','strcasecmp','qsort','strdup','strtol','strtod','lrintf','fprintf','putchar','fmin','fmax','localtime','fflush','isspace','isdigit','isalpha','tan','atan','atan2','exp','log','log10','fmod','memchr','vsprintf','vsnprintf','fgets','feof','remove','rename','strtoul','strtok','ldexp','modf'}
    FR={'sqrtf','sinf','cosf','tanf','atan2f','acosf','asinf','floorf','ceilf','fabsf','powf','expf','logf','fmodf'}; DR={'atof','sqrt','sin','cos','floor','ceil','pow','fabs','strtod','fmin','fmax','tan','atan','atan2','exp','log','log10','fmod','ldexp'}
    def call(s,nm,E_):
        if nm in('fclose','fread','fwrite','fseek','ftell','feof','fgets','fflush','fprintf') and E_:
            q=-1 if nm in('fread','fwrite','fgets') else 0
            if E_[q][1]=='void *': E_[q]=(f'static_cast<FILE *>({E_[q][0]})','FILE *',0)
        if nm=='__builtin_memmove': nm='memcpy'
        E2=[]
        for e in E_:
            if e[1]=='long long' and re.fullmatch(r'0x[0-9a-f]{9,}',e[0]):
                v=int(e[0],16)
                for z in(v&0xffffffff,v>>32): c=cstr(z); E2.append((c,'char *',0) if c else (str(z) if z<10 else hex(z),'int',0))
            else: E2.append(e)
        E_=E2; T=s.T.get(nm) or []
        if T and isinstance(T[-1],tuple): return (T[-1][1]+'::GetInstance()',T[-1][2]+' *',0)
        if nm.startswith('_lua') and nm[1:] in LUA:
            r,q=LUA[nm[1:]]; s.pro.add(f'extern "C" {r}{"" if r[-1]=="*" else " "}{nm[1:]}({q});'); o=[]
            for e,p in zip(E_,split(q)): o.append(e[0] if not('char *' in p and isp(e[1]) and e[1]!='char *') else f'reinterpret_cast<const char *>({e[0]})')
            return (f'{nm[1:]}({", ".join(o)})',{'const char *':'char *','lua_State *':'void *','float':'float','size_t':'unsigned int'}.get(r,r),0)
        if nm in s.LIB or nm.lstrip('_') in s.LIB and not T:
            n=nm.lstrip('_'); return (f'{n}({", ".join(e[0] for e in E_)})','float' if n in s.FR else 'double' if n in s.DR else 'void *' if n in('memcpy','memset','malloc','calloc','realloc','memmove') else 'char *' if n in('strstr','strchr','strrchr','strcpy','strcat','strncpy','strdup') else 'int',0)
        if nm=='ABS' or nm=='SQRT': return (('fabsf' if nm=='ABS' else 'sqrtf')+f'({E_[0][0]})','float',0)
        if nm.startswith('operator'): raise No('@op '+nm)
        hs=[s.k.A[t] for t in T if t in s.k.A]
        if not hs and T and '::~' not in nm and '::' in nm:
            z=s.tmpl(T[0],nm,E_)
            if z: return z
        if not hs and T and '::~' not in nm and 'operator' not in nm:
            d=synth(s.k,T[0])
            if d:
                if d.par is None: s.pro.add(f'extern "C" {d.ret} {d.name}(...);'); d.par=[]; return (f'{d.name}({", ".join(e[0] for e in E_)})',d.ret,0)
                s.pro.add((f'namespace {d.ns.replace("::"," { namespace ")} {{ ' if d.ns else '')+(d.mods if 'static' not in d.mods else 'static ')+d.ret+' '+d.name+'('+', '.join(d.par)+');'+(' }'*(d.ns.count('::')+1) if d.ns else '')); hs=[d]
        if not hs: raise No('call without a declaration'+(' std' if nm.startswith('std::') else ''))
        if len(hs)>1:
            n=len(E_); q=[h for h in hs if len(h.par)+(1 if h.cls and 'static' not in h.mods else 0)+(1 if s.byval(h) else 0)==n]; hs=q or hs
        H=hs[0]; mem=H.cls and 'static' not in H.mods
        if H.name.startswith('~') or H.cls and H.name==re.sub(r'<.*','',H.cls).split('::')[-1]: raise No('@cd '+nm)
        r=None
        if s.byval(H) and E_: r=E_[0]; E_=E_[1:]
        if mem:
            if not E_: o=('this',s.cs and s.cs+' *',0) 
            else: o=E_[0]; E_=E_[1:]
            if not o[1] or base(o[1])!=s.sid(H.cls) and not s.derived(base(o[1]),s.sid(H.cls) or H.cls) or o[1].count('*')!=1: o=(f'reinterpret_cast<{H.cls} *>({o[0]})',(s.sid(H.cls) or 'void')+' *',0)
            E_=s.fill(E_,H,o)
            q=H.cls+'::' if 'virtual' in H.mods or H.slot is not None else ''
            c=(f'{s.dot(o,True)}{q}{H.name}({s.args(E_,H)})',s.ret(H),0)
        else: E_=s.fill(E_,H,None); c=(f'{H.cls+"::" if H.cls and H.cls!=s.cls else H.ns+"::" if H.ns else ""}{H.name}({s.args(E_,H)})',s.ret(H),0)
        if c[1] and H.ret.strip().endswith('&'): c=('&'+c[0],c[1],1)
        return s.asg(r,c) if r else c
    def tmpl(s,t,nm,E_):
        n=g.dem(t); k=0; at=[]
        for i,c in enumerate(n):
            k+=(c in '<(')-(c in '>)')
            if k==0 and n[i:i+2]=='::': at.append(i)
            if c=='(' and k==1 and not n.startswith('(anonymous namespace)',i): break
        if nm=='gameswf::destruct': 
            a=E_[0] if E_ else ('this',None,0); return (f'gameswf::destruct({a[0]})','void',0)
        if not at or '<' not in n[:at[-1]]: return None
        m=n[at[-1]+2:i]; m=re.sub(r'<.*','',m); par=split(n[i+1:n.rindex(')')])
        d=Decl(); d.mods=''; d.ret=''; d.name=m; d.cls=''; d.slot=None; d.addr=t; d.ns=''; d.raw=''; d.par=par; d.const=False; d.line=0
        if not E_: return None
        o=E_[0]; A=E_[1:]
        if m.startswith('_M_') and not(m=='_M_insert' and len(A)==2) : raise No('container inside')
        if not o[1] or base(o[1]) in PR:
            q=re.match(r'^(?:reinterpret|static)_cast<[^()]*>\((.*)\)$',o[0],re.S)
            if not q or not bal(q[1]): raise No('container of unknown type')
            o=(q[1],s.org.get(o[0]),1 if q[1][0] in '&*' else 0)
        if m=='_M_insert': m='push_back'; A=A[1:]; d.par=par[1:]
        A=s.fill(A,d,o); X=[]
        for e,p in zip(A,d.par):
            if e[1]=='@raw': X.append(e[0]); continue
            if p.endswith('&'):
                q=re.match(r'^(?:reinterpret|static)_cast<[^()]*>\((&.*)\)$',e[0],re.S)
                if q and bal(q[1]): e=(q[1],s.org.get(e[0]),1)
                if isp(e[1]) or e[0][0]=='&' or e[1] is None: X.append(s.star(e)[0])
                else: X.append(e[0])
            else: X.append(e[0])
        if m in('assign','operator=') and len(X)==1: return (f'{s.P(s.star(o),1)} = {X[0]}',None,3)
        if m in('append','operator+=') and len(X)==1 and 'basic_string' in n[:at[-1]]: return (f'{s.P(s.star(o),1)} += {X[0]}',None,3)
        if m.startswith('operator'): raise No('@op '+m)
        return (f'{s.dot(o,True)}{m}({", ".join(X)})',None,0)
    def fill(s,E_,H,o):
        n=len(H.par)
        if len(E_)>=n or H.par[-1:]==['...']: return E_
        if o is not None and s.cls is not None and not s.cls: return E_
        for i in range(len(E_),n):
            if i<len(s.pn) and s.h.par[i].rstrip('&').count('*')==H.par[i].rstrip('&').count('*') and s.h.par[i].endswith('&')!=H.par[i].endswith('&'): E_=E_+[(s.pn[i],'@raw',0)]; continue
            if i>=len(s.pn) or s.h.par[i].count('*')+s.h.par[i].count('&')!=H.par[i].count('*')+H.par[i].count('&'): raise No('arguments of a jump')
            E_=E_+[('&'+s.pn[i] if s.pn[i] in s.ref else s.pn[i],s.v.get(s.pn[i]),1 if s.pn[i] in s.ref else 0)]
        return E_
    # ---- statements
    def S(s,L,ind,top=False):
        o=[]; i=0; I='    '*ind
        while i<len(L):
            n=L[i]; i+=1; t=n.type
            if t=='comment': continue
            if t=='declaration':
                x=s.tx(n).rstrip(';').strip()
                m=re.match(r'^(.*?[\s*])(\w+)((?:\s*\[\w+\])*)$',x,re.S)
                if not m:
                    m=re.match(r'^.*\(\*+(\w+)\)\(.*\)$',x)
                    if m: s.v[m[1]]='void *'; s.pre.add(m[1]); continue
                    raise No('declaration')
                ty=nt(m[1])
                if ty=='PFN_': s.v[m[2]]='void *'; s.pre.add(m[2]); continue
                if base(ty).startswith('undefined'): raise No('type')
                s.v[m[2]]=ty+(' *' if m[3] and not isp(ty) else '*' if m[3] else ''); s.decls[m[2]]=(ty,m[3].strip()); continue
            if t=='expression_statement':
                if not n.named_children: continue
                e=n.named_children[0]
                try: x=s.st(e,L,i)
                except No as z:
                    if str(z)=='@vtstore': continue
                    raise
                if x is None: continue
                if isinstance(x,tuple): x,i=x
                if x: o.append(I+x+';')
                continue
            if t=='return_statement':
                c=[z for z in n.named_children if z.type!='comment']
                if not c or s.ctor or s.dtor: 
                    if i<len(L) or ind>1: o.append(I+'return;')
                    continue
                w=s.h.ret.strip()
                if s.res:
                    if s.tx(c[0])=='result': continue
                e=s.E(c[0])
                if e[0].startswith('return '): o.append(I+e[0]+';'); continue
                if w=='void' and (re.search(r'\w\(',re.sub(r'\w+_cast<[^()]*>\(','',e[0])) or e[2]==3): o.append(I+e[0]+';')
                if w=='void':
                    if ind>1: o.append(I+'return;')
                    continue
                o.append(I+'return '+s.rv(e)+';'); continue
            if t=='if_statement':
                c=s.E(n.child_by_field_name('condition')); a=n.child_by_field_name('consequence'); b=n.child_by_field_name('alternative')
                o.append(f'{I}if ({c[0]}) {{'); o+=s.S(s.bl(a),ind+1); 
                if b:
                    b=b.named_children[0] if b.type=='else_clause' else b
                    if b.type=='if_statement': q=s.S([b],ind); o.append(f'{I}}} else {q[0].strip()}'); o+=q[1:]; continue
                    o.append(I+'} else {'); o+=s.S(s.bl(b),ind+1)
                o.append(I+'}'); continue
            if t=='while_statement':
                c=s.E(n.child_by_field_name('condition')); o.append(f'{I}while ({c[0]}) {{'); o+=s.S(s.bl(n.child_by_field_name('body')),ind+1); o.append(I+'}'); continue
            if t=='do_statement':
                o.append(I+'do {'); o+=s.S(s.bl(n.child_by_field_name('body')),ind+1); c=s.E(n.child_by_field_name('condition')); o.append(f'{I}}} while ({c[0]});'); continue
            if t=='for_statement':
                q=[]
                for k in('initializer','condition','update'):
                    z=n.child_by_field_name(k); q.append(s.E(z)[0] if z and z.type!='comma_expression' else '' if not z else ', '.join(s.E(y)[0] for y in z.named_children))
                o.append(f'{I}for ({q[0]}; {q[1]}; {q[2]}) {{'); o+=s.S(s.bl(n.child_by_field_name('body')),ind+1); o.append(I+'}'); continue
            if t in('break_statement','continue_statement'): o.append(I+t.split('_')[0]+';'); continue
            if t=='compound_statement': o+=s.S(n.named_children,ind); continue
            if t=='switch_statement':
                c=s.E(n.child_by_field_name('condition')); o.append(f'{I}switch ({c[0]}) {{')
                for q in n.child_by_field_name('body').named_children:
                    if q.type!='case_statement': continue
                    v=q.child_by_field_name('value'); o.append(I+('case '+s.tx(v)+':' if v else 'default:')); K_=[z for z in q.named_children if z!=v]; o+=s.S(K_,ind+1)
                o.append(I+'}'); continue
            if t=='goto_statement': s.goto=True; o.append(I+s.tx(n).rstrip(';')+';'); continue
            if t=='labeled_statement':
                s.goto=True; c=n.named_children; o.append(I[4:]+s.tx(c[0])+':'); K=c[1:]
                z=s.S(K+L[i:],ind,top); i=len(L); o+=z if z else [I+';']; continue
            raise No('statement '+t)
        return o
    def bl(s,n): return n.named_children if n.type=='compound_statement' else [n]
    def rv(s,e):
        w=s.h.ret.strip()
        if w.endswith('&'):
            m=re.match(r'^reinterpret_cast<(?:int|unsigned int)>\((.*)\)$',e[0],re.S)
            if m and bal(m[1]): e=(m[1],s.org.get(e[0],'void *'),1 if m[1][0] in '&*' else 0)
            t=s.ret(s.h)
            if t and isp(e[1]) and e[1]!=t and not s.derived(base(e[1]),base(t)): z=s.conv(e[0],e[1],t); e=(z,t,1 if z[0] in '&*' else 0)
            return s.star(e)[0] if isp(e[1]) or e[0].startswith('&') else e[0]
        t=s.ret(s.h)
        if s.byval(s.h): return e[0]
        if t and isp(t): return s.conv(e[0],e[1],t)
        if e[1] and isp(e[1]) and w!='bool': return f'reinterpret_cast<{w}>({e[0]})' if e[0]!='0' else '0'
        if w not in('int','unsigned int','unsigned','float','double','bool','char','unsigned char','short','unsigned short','signed char','long') and not s.sid(w): return f'static_cast<{w}>({e[0]})'
        return e[0]
    def cd(s,n):
        """(name, args) if n is a call of a constructor or destructor or of operator new/delete"""
        if n.type!='call_expression': return None
        f=s.tx(n.child_by_field_name('function')).replace(' ',''); f=f.replace('OPNEWA','operator new[]').replace('OPDELA','operator delete[]').replace('OPNEW','operator new').replace('OPDEL','operator delete').replace('::DTOR_','::~'); p=f.split('::')
        if f.startswith(('operator new','operator delete')) or len(p)>1 and (p[-1]==p[-2] or p[-1].startswith('~')): return f,n.child_by_field_name('arguments').named_children
        if f in('GlitchAlloc','GlitchFree'): return None
        return None
    def stdbase(s,nm):
        c=nm.rsplit('::',1)[0]
        if c.startswith('std::'):
            for x in getattr(s.k,'BT',{}).get(s.cls.split('::')[-1],()):
                if c in x: return x
            raise No('base class')
        return c
    def H(s,nm,n):
        hs=[s.k.A[t] for t in s.T.get(nm,()) if t in s.k.A]; q=[h for h in hs if len(h.par)==n]; return (q or hs or [None])[0]
    def st(s,e,L,i):
        """one expression statement; may look at the following ones"""
        def nx(j): 
            while j<len(L) and L[j].type=='comment': j+=1
            return (L[j].named_children[0],j+1) if j<len(L) and L[j].type=='expression_statement' and L[j].named_children else (None,j)
        if e.type=='call_expression' and s.tx(e).startswith('RETP('): return 'return '+s.E(e.child_by_field_name('arguments').named_children[0])[0]
        lhs=None; c=e
        if e.type=='assignment_expression' and s.alias and s.tx(e.child_by_field_name('left'))==s.alias and s.tx(e.child_by_field_name('operator'))=='=':
            r=s.E(e.child_by_field_name('right')); v='target'
            if r[2]==9 or v in s.v: raise No('object changes')
            t=r[1] if r[1] and isp(r[1]) else None
            if not t: raise No('object changes')
            s.alias=None; s.v[v]=t; s.decls[v]=(t,''); s.b=s.b; s.sub={'a0':v}; return f'{v} = {r[0]}'
        if e.type=='assignment_expression' and s.tx(e.child_by_field_name('operator'))=='=':
            lhs=e.child_by_field_name('left'); c=e.child_by_field_name('right')
            while c.type in('cast_expression',): c=c.child_by_field_name('value')
            if s.tx(lhs) in s.pre and (q:=s.vtsub(c) or s.rawv(c)):
                if not hasattr(s,'fp'): s.fp={}
                s.fp[s.tx(lhs)]=(('@vt',q[0],9),'pure_%X'%q[1],q[1]); return None
            if c.type=='field_expression' and s.tx(lhs) in s.pre:
                q=s.E(c.child_by_field_name('argument'))
                if q[0]=='@vt':
                    if not hasattr(s,'fp'): s.fp={}
                    s.fp[s.tx(lhs)]=(q,s.tx(c.child_by_field_name('field'))); return None
        k=s.cd(c)
        if k:
            nm,A=k
            if nm.startswith('operator new') and lhs is not None:
                n2,j=nx(i); r=None
                if n2 is not None:
                    w=n2
                    if w.type=='assignment_expression': w=w.child_by_field_name('right')
                    k2=s.cd(w)
                    if k2 and k2[1] and re.sub(r'\W','',s.tx(k2[1][0])).endswith(re.sub(r'\W','',s.tx(lhs))) and not k2[0].startswith('operator') and '~' not in k2[0]:
                        H=s.H(k2[0],len(k2[1])-1); C=H.cls if H else k2[0].rsplit('::',1)[0]
                        hint=''
                        if len(A)==2:
                            hv=s.E(A[1])[0]; hint=f'(swf::MEM_HINT_{hv}) ' if hv=='0' else f'(static_cast<swf::MemHint>({hv})) '
                        l=s.E(lhs); x=f'new {hint}{C}({s.args([s.E(z) for z in k2[1][1:]],H)})'
                        if x.endswith('()'): x=x[:-2]
                        sd=s.sid(C); return f'{l[0]} = {s.conv(x,(sd or "void")+" *",l[1])}',j
                l=s.E(lhs); z=s.E(A[0])
                if '[' in nm and l[1] and isp(l[1]) and base(l[1]) in('char','unsigned char'): return f'{l[0]} = new {s.cpp(deref(l[1]))}[{z[0]}]'
                raise No('operator new without a constructor')
            if nm.startswith('operator delete'):
                if s.dtor and re.sub(r'\W','',s.tx(A[0])).endswith('THIS'): return None
                z=s.E(A[0]); return ('delete[] ' if '[' in nm else 'delete ')+s.P(z,1)
            if '::~' in nm:
                if not A: 
                    if s.dtor: return None
                    raise No('destructor')
                z=s.E(A[0])
                if s.dtor and (z[0]=='this' or z[0].startswith('&') and re.fullmatch(r'&\w+',z[0])): return None
                if re.fullmatch(r'&\w+',z[0]) and z[0][1:] in s.decls: return None
                n2,j=nx(i); k2=s.cd(n2) if n2 is not None else None
                if k2 and k2[0].startswith('operator delete') and s.tx(k2[1][0]).split(')')[-1]==s.tx(A[0]).split(')')[-1]: return 'delete '+s.P(z,1),j
                raise No('destructor')
            H=s.H(nm,len(A)-1)
            if not A: raise No('constructor')
            z=s.E(A[0]); Y=[s.E(y) for y in A[1:]]; Y=[(s.star(y)) if nm.startswith('std::') and isp(y[1]) and base(y[1]) not in PR else y for y in Y]; q=s.args(Y,H)
            if s.ctor and z[0]=='this':
                if q: s.init.append(f'{(H.cls if H else s.stdbase(nm))}({q})')
                return None
            if s.ctor and re.fullmatch(r'&\w+',z[0]) and z[0][1:] not in s.decls:
                if q: s.init.append(f'{z[0][1:]}({q})')
                return None
            if re.fullmatch(r'&\w+',z[0]) and z[0][1:] in s.decls:
                v=z[0][1:]; s.decls.pop(v); return f'{H.cls if H else nm.rsplit("::",1)[0]} {v}'+(f'({q})' if q else '')
            raise No('constructor')
        x=s.E(e)
        if x[2]==9: return None
        if s.alias and False: pass
        return x[0]
    def text(s):
        s.useres=False; L=s.f.named_children; B=s.S(L,1,True); H=s.h
        if re.search(r'\bresult\b','\n'.join(B)):
            f=[x for x in fields(s.k,s.sid(H.ret)) if not x.startswith(('gap_','vt'))]; W=[re.match(r'^    result\.(\w+) = (.*);$',x) for x in B]; n=len(f)
            if len(B)>=n and all(W[-n:]) and [w[1] for w in W[-n:]]==f and 2<=n<=4 and not any(re.search(r'\bresult\b',x) for x in B[:-n]) and not any('result' in w[2] for w in W[-n:]): B=B[:-n]+['    return '+H.ret+'('+', '.join(w[2] for w in W[-n:])+');']
            else: B=['    '+H.ret+' result;']+[re.sub(r'^( *)return;$',r'\1return result;',x) for x in B]+['    return result;']
        for v,(ty,ar) in list(s.decls.items()):
            J='\n'.join(B)
            if ar and '][' not in ar and not re.search(r'\b'+v+r'\[(?!0\])',J): B=re.sub(r'(?<![\w.>&])'+v+r'\b(?!\[)','&'+v,J).replace(v+'[0]',v).replace('reinterpret_cast<int *>(&'+v+')','&'+v if ty=='int' else 'reinterpret_cast<int *>(&'+v+')'); B=re.sub(r'\*reinterpret_cast<(?:unsigned )?int \*>\(&'+v+r'\)',v,B).split('\n'); s.decls[v]=(ty,'')
        # declarations: where the first value is given, if that stands in the outer block
        for v,(ty,ar) in list(s.decls.items()):
            if not any(re.search(r'\b'+v+r'\b',x) for x in B): continue
            t=s.cpp(ty); d=t+('' if t.endswith('*') else ' ')+v+ar; i=next(i for i,x in enumerate(B) if re.search(r'\b'+v+r'\b',x))
            m=re.match(r'^    '+v+r' = (.*;)$',B[i])
            if getattr(s,'goto',False): B.insert(0,'    '+d+';')
            elif m and not ar and not re.search(r'\b'+v+r'\b',m[1]): B[i]=f'    {d} = {m[1]}'
            else:
                m=re.match(r'^( +)'+v+r' = (.*;)$',B[i]); ind=len(m[1]) if m else 0; j=i
                while m and j<len(B) and (len(B[j])-len(B[j].lstrip())>=ind): j+=1
                if m and not ar and not re.search(r'\b'+v+r'\b',m[2]) and not any(re.search(r'\b'+v+r'\b',x) for x in B[j:]) : B[i]=f'{m[1]}{d} = {m[2]}'
                else: B.insert(0,'    '+d+';')
        if s.opt.get('init') and s.ctor:
            while B:
                m=re.match(r'^    (m_\w+) = (.*);$',B[0])
                if not m: break
                s.init.append(f'{m[1]}({m[2]})'); B.pop(0)
        P=[]
        for n,x in zip(s.pn,H.par):
            if x=='...': P.append(x); continue
            m=re.search(r'\(\*\)',x)
            if m: P.append(x[:m.start()]+'(*'+n+')'+x[m.end():]); continue
            m=re.match(r'^(.*?)((?:\s*\[\d*\])+)$',x)
            if m: P.append(m[1]+' '+n+m[2]); continue
            m=re.match(r'^(.*[*&\s>])([a-z_]\w*)$',x)
            if m and m[2] not in('int','char','float','bool','double','short','long','unsigned'): x=m[1].strip()
            P.append(x+('' if x[-1] in '*&' else ' ')+n)
        nm=(H.cls+'::' if H.cls else H.ns+'::' if H.ns else '')+H.name; r=H.ret
        h=(r+('' if not r or r[-1] in '*&' else ' ') if r else '')+nm+'('+', '.join(P)+')'+(' const' if H.const else '')
        i='\n    : '+', '.join(s.init) if s.init else ''
        return ''.join(x+'\n' for x in sorted(s.pro))+('\n' if s.pro else '')+h+i+'\n{\n'+'\n'.join(B)+('\n' if B else '')+'}\n'
_gl=[0,'']
def GLT():
    m=os.stat(INC+'/globals.h').st_mtime
    if _gl[0]!=m: _gl[:]=[m,open(INC+'/globals.h').read()]
    return _gl[1]
LUA={'lua_pushinteger':('void','lua_State *, int'),'lua_pushnumber':('void','lua_State *, float'),'lua_pushboolean':('void','lua_State *, int'),'lua_pushstring':('void','lua_State *, const char *'),'lua_pushnil':('void','lua_State *'),
'lua_tointeger':('int','lua_State *, int'),'lua_tonumber':('float','lua_State *, int'),'lua_toboolean':('int','lua_State *, int'),'lua_tolstring':('const char *','lua_State *, int, unsigned int *'),'lua_gettop':('int','lua_State *'),'lua_settop':('void','lua_State *, int'),
'lua_type':('int','lua_State *, int'),'lua_getfield':('void','lua_State *, int, const char *'),'lua_setfield':('void','lua_State *, int, const char *'),'lua_isnumber':('int','lua_State *, int'),'lua_isstring':('int','lua_State *, int'),'lua_pushvalue':('void','lua_State *, int'),
'lua_remove':('void','lua_State *, int'),'lua_insert':('void','lua_State *, int'),'lua_call':('void','lua_State *, int, int'),'lua_pcall':('int','lua_State *, int, int, int'),'lua_pushcclosure':('void','lua_State *, int (*)(lua_State *), int'),'lua_yield':('int','lua_State *, int'),'lua_resume':('int','lua_State *, int'),
'lua_close':('void','lua_State *'),'lua_newthread':('lua_State *','lua_State *'),'lua_rawgeti':('void','lua_State *, int, int'),'lua_rawseti':('void','lua_State *, int, int'),'lua_createtable':('void','lua_State *, int, int'),'lua_next':('int','lua_State *, int'),'lua_status':('int','lua_State *'),'lua_error':('int','lua_State *')}
FLIP={'<':'>','>':'<','<=':'>=','>=':'<=','==':'==','!=':'!='}
_td={}
def TD():
    """typedefs of the headers: last name -> type"""
    if not _td:
        _td['']=''
        for p,_,fs in os.walk(INC):
            for f in fs:
                ns=[]
                for l in open(p+'/'+f,errors='replace'):
                    m=re.match(r'\s*namespace ([\w:]+(?: \{ namespace \w+)*)',l)
                    if m: ns=re.sub(r' \{ namespace ','::',m[1])
                    m=re.match(r'\s*typedef ([^();]+?[>\w*])\s+(\w+);',l)
                    if m and not m[2] in('value_type','iterator','const_iterator') and '<' in m[1]: 
                        t=m[1]; _td.setdefault(m[2],t if '::' in t.split('<')[0] or not ns else ns+'::'+t)
    return _td
def ARR():
    return 'operator[]' in open(INC+'/gameswf/array.h').read()
LV={'*':3,'/':3,'%':3,'+':4,'-':4,'<<':5,'>>':5,'<':6,'>':6,'<=':6,'>=':6,'==':7,'!=':7,'&':8,'^':9,'|':10,'&&':11,'||':12}
def bal(x):
    k=0
    for c in x:
        k+=(c=='(')-(c==')')
        if k<0: return False
    return k==0
def topop(x):
    """operator that binds weakest"""
    k=0; b=None; i=0
    for m in re.finditer(r'"(?:\\.|[^"])*"|<(?=[\w: *<>]+>\()|(?<=[\w*])>(?=\()|[()\[\]]| (<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%<>&^|]) ',x):
        if m[0] in('(','['): k+=1
        elif m[0] in(')',']'): k-=1
        elif m[1] and k==0 and (b is None or LV[m[1]]>=LV[b]): b=m[1]
    return b
def repair(t,err):
    """changes the text by what the compiler says; None: no idea"""
    L=t.split('\n'); ch=False; done=set()
    for l in err.split('\n'):
        m=re.match(r'(\d+): error: (.*)',l)
        if not m or m[1] in done or int(m[1])>len(L): continue
        i=int(m[1])-1; e=m[2]; x=L[i]
        if 'casts away const' in e: x=re.sub(r'(reinterpret|static)_cast<(?!const )([\w:<>, ]+?) \*>',r'\1_cast<const \2 *>',x)
        elif 'invalid static_cast' in e: x=re.sub(r'static_cast<([^<>]*\*)>',r'reinterpret_cast<\1>',x)
        elif (q:=re.match(r"cannot convert '(.*?)' to '(.*?)' in (initialization|return|assignment)",e)):
            A=re.sub(r'(?<! )\*',' *',q[1],1); T=re.sub(r'(?<! )\*',' *',q[2],1)
            if q[3]=='initialization' and (z:=re.match(r'^(\s*)(.*?[ *])(\w+) = ',x)): x=z[1]+A+('' if A[-1]=='*' else ' ')+z[3]+' = '+x[z.end():]
            elif q[3]=='return' and '*' in q[1] and '*' in q[2] and (z:=re.match(r'^(\s*return )(.*);$',x)): x=f'{z[1]}reinterpret_cast<{T}>({z[2]});'
            elif q[3]=='assignment' and '*' in q[1] and '*' in q[2] and (z:=re.match(r'^(\s*[^=]* = )(.*);$',x)): x=f'{z[1]}reinterpret_cast<{T}>({z[2]});'
            elif q[3]=='assignment' and q[2] in('int','unsigned int') and re.search(r'reinterpret_cast<(?:unsigned )?int \*>',x): x=x
        elif (q:=re.match(r"invalid conversion from '(.*?)' to '(.*?)'",e)): pass
        elif 'comparison between pointer and integer' in e and (z:=re.search(r'reinterpret_cast<int \*>',x)): x=x.replace(z[0],'reinterpret_cast<void **>',1)
        if x!=L[i]: L[i]=x; ch=True; done.add(m[1])
    return '\n'.join(L) if ch else None
_SB={}
def sibs(a):
    """all addresses with the same name (constructor and destructor variants), the largest first"""
    I=t9.info()
    if not _SB:
        for x in I['A']:
            if re.search(r'[CD][012]E',I['F'][x][0]): _SB.setdefault(g.dem(x),[]).append(x)
        for v in _SB.values(): v.sort(key=lambda x:('210'.index(re.search(r'[CD]([012])E',I['F'][x][0])[1]),x))
    return _SB.get(g.dem(a),[a]) if re.search(r'[CD][012]E',I['F'][a][0]) else [a]
def camel(c):
    c=re.sub(r'<.*','',c).split('::')[-1]
    if re.match(r'[CIS][A-Z]',c): c=c[1:]
    m=re.match(r'[A-Z]+(?=[A-Z][a-z])|[A-Z]+$|[A-Z]',c); c=(m[0].lower()+c[len(m[0]):]) if m else c
    return c.lstrip('_') or 'object'
KW=set('int char float bool double short long unsigned signed void new delete class struct union enum this if else for while do switch case default break continue return const static virtual public private protected operator template typename namespace using sizeof true false goto friend inline extern auto register volatile mutable explicit and or not xor time index text object'.split())-{'text','index','object'}
def names(t):
    """a1, v1 ... get names from their types"""
    N={}; body=t; k=know(); last=getattr(k,'last',None)
    if last is None: last=k.last={c.split('::')[-1] for c in k.cls|{h.cls for h in k.A.values()}}
    used=set(re.findall(r'\b[A-Za-z_]\w*\b',t)); h=t.index('\n{'); head=t[:h]
    one=len(re.findall(r'\ba\d+\b',head[:head.index('\n    :')] if '\n    :' in head else head))==1
    for m in re.finditer(r'((?:const )?(?:unsigned |signed )?[\w:]+(?:<[^;()]*?>)?(?: \*+| &| \*&)?) ?\b(a\d+|v\d+|thiz_\d+|object_\d+)\b(?= = |;|,|\)|\[)',t):
        ty,v=m[1],m[2]
        if v in N or ty.split(' ')[0] in('return','delete','new','case'): continue
        b=re.sub(r'\bconst\b|[*& ]','',ty); p='*' in ty; par=v[0]=='a'
        if b in('char','wchar_t'): n='text' if p else 'character'
        elif b=='bool': n='enabled' if par else 'result_' if False else 'ok'
        elif b in('int','unsignedint','unsigned','short','unsignedshort','long','unsignedchar','signedchar'): n=('values' if p else 'value') if par else ('items' if p else 'i' if re.search(r'\b'+v+r'(\+\+| \+= 1| = '+v+r' \+ 1)',t) or re.search(r'\+\+'+v,t) else 'count' if False else 'number')
        elif b in('float','double'): n='value' if par else 'amount'
        elif b=='void': n='data'
        elif b=='lua_State': n='state'
        else: n=camel(b)
        if re.search(r'::(set|Set)\w*\(',head) and par and one: n='value'
        if n in KW or n in last or not re.match(r'[a-zA-Z_]\w*$',n): n='a_'+n if not n.startswith('a_') else n
        q=n; i=2
        while q in used or q in N.values(): q=n+str(i); i+=1
        N[v]=q
    return re.sub(r'\b('+'|'.join(N)+r')\b',lambda m:N[m[0]],t) if N else t
def files():
    """class -> header"""
    k=know()
    if not hasattr(k,'H'):
        k.H={}
        for p,_,fs in os.walk(INC):
            for f in fs:
                r=os.path.relpath(p+'/'+f,INC)
                if '/' in r: 
                    ns=r[:-2].replace('/','::'); k.H.setdefault(ns[6:] if ns.startswith('game::') else ns,r)
    return k.H
def keystub(a):
    """definition of the first virtual function that is neither pure nor inline: the file with it holds the virtual table. -> (text, address)"""
    k=know(); H=sib(k,a)
    if not H or not H.cls: return None
    L=sorted((sl,d) for (c,sl),d in k.S.items() if c==H.cls and '{' not in d.raw and '= 0' not in d.raw and 'HEADER_INLINE' not in d.mods and 'EMPTY_BODY' not in d.raw)
    if not L: return None
    d=min((x[1] for x in L),key=lambda d:d.line)
    if d.addr==H.addr or d.name==H.name: return None
    return f"{d.ret}{'' if not d.ret or d.ret[-1] in '*&' else ' '}{d.cls}::{d.name}({', '.join(d.par)}){' const' if d.const else ''} {{ {'return *('+d.ret[:-1]+'*)0;' if d.ret.endswith('&') else ''} }}\n",d.addr
VAR=[(r'\n    if \((\w+) != (\w+)\) \{\n        return static_cast<unsigned int>\(\1\) < 2;\n    \}\n    return 1;',r'\n    if (\1 == \2) {\n        return true;\n    }\n    if (\1 == 1) {\n        return true;\n    }\n    return \1 == 0;'),
(r'return ([\w.\->]+)\.get\(\) != 0;',r'return \1;'),(r'return ([\w.\->()]+) != 0;',r'return \1 ? true : false;'),(r'return ([\w.\->()]+) == 0;',r'return !\1;'),(r'return ([\w.\->()]+) != 0;',r'return \1;'),
(r'& 0xffff;',r';'),(r'return static_cast<bool>\((.*)\);\n\}',r'return \1;\n}'),(r'\breturn 1;','return true;'),(r'\n    (.*[ *])(\w+) = (.*);\n    return \2;\n\}',r'\n    return \3;\n}')]
def cands(a,draft):
    """-> [definitions], reason if none"""
    o=[]; why=''; H=sib(know(),a)
    if len(sibs(a))>1 and a!=sibs(a)[0]: return [],'sibling'
    if not H and t9.info()['F'][a][0].startswith(('___tcf','__GLOBAL')): return [],'static initialiser'
    if H and (H.name.startswith('~')): o.append(f'{H.cls}::{H.name}()\n{{\n}}\n')
    for opt in({},{'init':1}):
        try: t=Gen(a,draft,opt).text()
        except No as e: why=str(e); break
        except (KeyError,IndexError,ValueError,AttributeError,TypeError) as e: why='bug '+type(e).__name__+' '+str(e)[:60]+' line '+str(e.__traceback__.tb_next.tb_lineno if e.__traceback__.tb_next else 0); break
        if t not in o: o.append(t)
        if '\n    m_' not in t or not H.cls or H.name!=H.cls.split('::')[-1]: break
    for t in list(o):
        m=re.search(r'\n    return ([^;|&?]+) \|\| ([^;|&?]+);\n\}',t)
        if m: o.append(t[:m.start()]+f'\n    if ({m[1]}) {{\n        return true;\n    }}\n    return {m[2]};\n}}'+t[m.end():]); o.append(t[:m.start()]+f'\n    if ({m[2]}) {{\n        return true;\n    }}\n    return {m[1]};\n}}'+t[m.end():])
        m=re.search(r'\n    return ([^;|&?]+) && ([^;|&?]+);\n\}',t)
        if m: o.append(t[:m.start()]+f'\n    if (!({m[1]})) {{\n        return false;\n    }}\n    return {m[2]};\n}}'+t[m.end():])
    for t in list(o):
        for x,y in VAR:
            u=re.sub(x,y,t)
            if u!=t and u not in o: o.append(u)
    return o[:14],why
if __name__=='__main__':
    A=[int(x,16) for x in sys.argv[2:]]; T=typed.get(A)
    for a in A: print(T.get(a)); o,w=cands(a,T.get(a,'')); print('\n'.join(o) or w); print('---',w)
