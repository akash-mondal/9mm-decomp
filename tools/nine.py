#!/usr/bin/env python3
"""nine: the shared work queue of the 9mm decompilation. All agents take, test and hand in work through it.
  nine claim --agent NAME --tier easy|medium|hard   next unit: neighbouring functions, usually of one class
  nine show NAME|ADDR ...        everything known about functions: draft, machine code, callers, open-source ancestor
  nine class NAME                the class as declared in the shared headers, and its finished functions
  nine check FILE [FUNCTION]     test the functions of a file against the original (nothing is stored)
  nine try FILE FUNCTION VARIANTS [--keep]   up to 40 versions of one function at once (VARIANTS: a file or - ; every version starts with "//// name", then the whole
                                 function, or blocks <<<< old ==== new >>>>); equal results are put together, --keep writes the best one into FILE
  nine submit FILE --agent NAME  test and store (do NOT run check before it: submit tests too, and prints what is not stored)
  nine skip NAME|ADDR --agent NAME --why TEXT     give a function back with the exact reason
  nine done --agent NAME         finish the unit
  nine name CLASS::FIELD NEWNAME --why TEXT       propose a good name for a field or placeholder method (applied everywhere later)
  nine asm|draft|refs NAME|ADDR  whole listing | whole draft | callers and users of a function or a global
  nine find TEXT                 search function names      nine status    progress in numbers"""
import sys,os,re,json,time,sqlite3,subprocess,fcntl,argparse,random,bisect,collections
from pathlib import Path
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9,todo,typed,quick
m9.MEM=quick
R=Path(t9.R); SRC=R/'src'; RAM=Path('/dev/shm/9mm'); INC=['-I',str(SRC/'include'),'-I',str(SRC)]
LEASE=1.2*3600; TIERS=('easy','medium','hard')
def W():
    d=sqlite3.connect(R/'work.db',timeout=120,isolation_level=None); d.row_factory=sqlite3.Row; d.execute('pragma journal_mode=wal'); d.execute('pragma synchronous=normal')
    d.executescript("""create table if not exists fn(addr integer primary key,unit text,cls text,size integer,state text not null default 'open',agent text,file text,ret integer,cov text,why text,tries integer default 0,at real);
create table if not exists unit(unit text primary key,cls text,tier text,prio real,size integer,n integer,file text,state text not null default 'open',agent text,at real);
create table if not exists ev(at real,agent text,what text,addr integer,info text);
create table if not exists fieldname(at real,agent text,old text,new text,why text);
create index if not exists fu on fn(unit); create index if not exists us on unit(state,tier,prio);"""); return d
def ev(d,ag,w,a=None,info=''): d.execute('insert into ev values(?,?,?,?,?)',(time.time(),ag,w,a,info[:900]))
_T={}
def dem(a): return todo.FN.get(a) or t9.info()['F'][a][0]
def depth0(s):
    o=[];k=0
    for c in s:
        if c=='<': k+=1
        elif c=='>': k-=1
        elif k==0: o.append(c)
    return ''.join(o)
def qual(a):
    s=dem(a)
    if s.startswith(('-[','+[')): return s[2:].split()[0]
    s=re.sub(r'^(non-virtual thunk to |virtual thunk to )','',s).replace('operator<<','operator_shl').replace('operator>>','operator_shr').replace('operator<=','operator_le').replace('operator>=','operator_ge').replace('operator->','operator_arrow').replace('operator<','operator_lt').replace('operator>','operator_gt').replace('(anonymous namespace)','anon'); s=depth0(s).split('(')[0]; s=s.split(' ')[-1] if 'operator ' not in s else s
    return '::'.join(s.split('::')[:-1])
def addrs(x):
    I=t9.info(); x=x.strip()
    if x in I['N2A']: return [I['N2A'][x]]
    if re.fullmatch(r'(0x)?[0-9a-fA-F]{3,8}',x) and int(x,16) in I['F']: return [int(x,16)]
    q=_T.get('byname')
    if q is None:
        q=_T['byname']=collections.defaultdict(list)
        for a in I['A']: s=dem(a); q[s].append(a); q[depth0(s).split('(')[0].split(' ')[-1]].append(a)
    if x in q: return q[x]
    m=[a for a in I['A'] if x in dem(a)]
    if 0<len(m)<=6: return m
    raise SystemExit(f"'{x}': "+(f'{len(m)} functions match, be more exact: '+'; '.join(f'{a:x} {dem(a)[:90]}' for a in m[:12]) if m else 'no such function'))
def ddb():
    if 'd' not in _T: _T['d']=sqlite3.connect(f'file:{RAM}/drafts.db?mode=ro&immutable=1',uri=True); _T['d'].row_factory=sqlite3.Row
    return _T['d']
def draft(a):
    r=ddb().execute('select * from draft where addr=?',(a,)).fetchone(); c=(r['c'] or '') if r else ''; c=re.sub(r'/\*.*?\*/\s*','',c,count=1,flags=re.S); return re.sub(r'\n\s*\n+','\n',c).strip(),r
def there(v):
    """what stands at this address of the original: function, text, named data"""
    I=t9.info(); L=_T.setdefault('lib',{v:k for k,v in I['D'].items()})
    if v in I['F']: return dem(v)[:110]
    if v in I['stubs']: return I['stubs'][v]
    if v in L: return L[v]
    if 0x44e000<=v<0x514000:
        b=I['real'][v-0x1000:v-0x1000+200].split(b'\0')[0]
        if len(b)>=2 and all(31<q<127 or q in(9,10,13) for q in b): return json.dumps(b.decode())
    return ''
def asm(a,mx=100000):
    import capstone
    I=t9.info(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); o=[]; pic=None
    L=_T.setdefault('lib',{v:k for k,v in I['D'].items()})
    for x in md.disasm(I['real'][a-0x1000:I['NEXT'][a]-0x1000],a):
        c=''; q=re.search(r'\[(e[a-ds][xip]) \+ (0x[0-9a-f]+)\]',x.op_str)
        if x.mnemonic=='pop' and o and o[-1].split('  ')[1]==f'call {hex(x.address)}': pic=(x.op_str,x.address)
        if pic and q and q[1]==pic[0]: c=there(pic[1]+int(q[2],16)&0xffffffff); c=c and f'{hex(pic[1]+int(q[2],16))} = {c}'
        for h in re.findall(r'0x[0-9a-f]{4,8}',x.op_str):
            v=int(h,16)
            if v in I['F']: c=dem(v)[:110]
            elif v in I['stubs']: c=I['stubs'][v]
            elif v in L: c=L[v]
            elif 0x44e000<=v<0x514000:
                b=I['real'][v-0x1000:v-0x1000+200].split(b'\0')[0]
                if len(b)>=2 and all(31<q<127 or q in(9,10,13) for q in b): c=json.dumps(b.decode())
                elif v>0: 
                    import struct
                    f=struct.unpack('<f',I['real'][v-0x1000:v-0xffc])[0]; c=f'float {f:.7g}' if 1e-6<abs(f)<1e9 else ''
        o.append(f'{x.address:x}  {x.mnemonic} {x.op_str}'+(f'   ; {c}' if c else ''))
        if len(o)>=mx: o.append('... (nine asm for the rest)'); break
    return '\n'.join(o)
def lib(a):
    if 'libs' not in _T: _T['libs']={x['addr']:x for x in json.load(open(R/'libs/libs.json')) if x.get('file')}
    x=_T['libs'].get(a)
    if not x: return ''
    m=re.search(r'line (\d+)',x['note'])
    if not m or not os.path.exists(x['file']): return ''
    L=open(x['file'],encoding='latin1').read().split('\n'); n=int(m[1])-1; o=[]; k=0; st=False
    for l in L[n:n+90]:
        o.append(l); k+=l.count('{')-l.count('}'); st|='{' in l
        if (st and k<=0) or (not st and ';' in l): break
    return f"OPEN-SOURCE ANCESTOR ({os.path.relpath(x['file'],R)}:{n+1}); the game's version may differ, the machine code decides:\n"+'\n'.join(o)
def sister(a):
    """what the MIT-licensed OpenGangstar projects know about the function of the same name (og/hints.json)"""
    if 'og' not in _T:
        try: _T['og']=json.load(open(R/'og/hints.json'))
        except OSError: _T['og']={}
    h=_T['og'].get(str(a)); o=[]
    if not h: return ''
    if 'file' in h: o.append(f"original source file: {h['file']}"+(f"; next to it there: {', '.join(h['near'])}" if h.get('near') else ''))
    if 'src' in h: o.append(f"SAME FUNCTION IN A SISTER GAME, rewritten by OpenGangstar ({h['src_from']}; for ARM, another version of the engine: field names, offsets, constants and calls may differ, the machine code here decides):\n{h['src']}")
    if 'gsw' in h: o.append(f"OPEN-SOURCE ANCESTOR, public domain, November 2008, the closest version known ({h['gsw_from']}); the game's version may differ, the machine code decides:\n{h['gsw']}")
    return '\n'.join(o)
RET=lambda:_T.setdefault('ret',json.load(open(t9.O+'/retuse.json')))
def show(x,full=False):
    I=t9.info()
    for a in addrs(x):
        z=I['NEXT'][a]-a; c,r=draft(a); u=RET().get(str(a),[0,0,0]); w=W().execute('select * from fn where addr=?',(a,)).fetchone()
        print(f"===== {a:x}  {dem(a)}\nsymbol {I['F'][a][0]}   {z} bytes   kind: {todo.cls(a)}"+(f"   state: {w['state']} {w['file'] or ''} {('('+w['why']+')') if w['why'] else ''}" if w and w['state']!='open' else ''))
        if u[2]: print(f'result: {u[2]} calls, used as a full register {u[0]} times, as a byte {u[1]} times'+(' -> probably void' if not u[0]+u[1] and u[2]>2 else ''))
        if I['INF'][a]['fr']: print('result: float/double')
        if I['INF'][a]['ret']==4: print('returns a class object by hidden pointer')
        for k in('callers','callees','globals','strings'):
            if r and r[k] and r[k] not in('[]','{}'):
                s=r[k]
                try:
                    l=json.loads(s) if s[0] in'[{' else [q.strip() for q in s.split(',')]; l=l if isinstance(l,list) else list(l.items())
                except Exception: l=[s]
                l=[(f'{int(q,16) if isinstance(q,str) else q:x} {dem(int(q,16) if isinstance(q,str) else q)[:100]}' if k in('callers','callees') and (isinstance(q,int) or re.fullmatch(r'0x[0-9a-f]+',str(q))) and (int(q,16) if isinstance(q,str) else q) in I['F'] else I['stubs'].get(int(q,16) if isinstance(q,str) and re.fullmatch(r'0x[0-9a-f]+',q) else q,str(q)[:110])) for q in l if not re.fullmatch(r'g_000[0-9a-f]{5}',str(q))]
                if l: print(f'{k}: '+('\n   ' if len(l)>2 else '')+('\n   ' if len(l)>2 else '; ').join(l[:14])+(f'\n   ... {len(l)} in all' if len(l)>14 else ''))
        s=sister(a); l=lib(a)
        if l and not('November 2008' in s and 'gameswf' in l): print(l)
        if s: print(s)
        if w and w['state'] in('pass','partial') and w['file'] and not full: print(f"already written: {SRC/w['file']}")
        k=_T.get('typed',{}).get(a)
        if k and k.count('\n')>1:
            print('DRAFT with the class layouts of the headers as they are now (v1, a1, ... are for you to name; ((int *)x)[n] is a field the header does not show properly yet; the other tool: nine draft):\n'+(k if full or k.count('\n')<330 else '\n'.join(k.split('\n')[:330])+'\n... (nine show -v for the rest)'))
        n=c.count('\n'); print(end='') if k and k.count('\n')>1 else print('DRAFT (by a tool; types and names are often wrong):\n'+(c if full or n<260 else '\n'.join(c.split('\n')[:260])+'\n... (nine draft for the rest)'))
        if z<=700 or full: print('MACHINE CODE (the truth; Intel syntax, arguments from [ebp+8], this first):\n'+asm(a))
        else: print(f'machine code: nine asm {a:x}')
def kls(n):
    I=t9.info(); s=n.split('::')[-1]; F=_T.get('hdr'); k=max([p.stat().st_mtime_ns for p in (SRC/'include').rglob('*.h*')] or [0])
    if not F or F[0]!=k:
        ix=collections.defaultdict(list)
        for p in (SRC/'include').rglob('*.h*'):
            t=p.read_text()
            for m in re.finditer(r'^[ \t]*(?:template\s*<[^;{]*?>\s*)?(?:class|struct|union|enum(?: class)?)\s+(\w+)[^;(){}]*\{',t,re.M): ix[m[1]].append((p,m.start()))
        F=_T['hdr']=(k,ix)
    H=F[1].get(s,[])
    for p,o in H[:4]:
        t=p.read_text(); k=0; e=o
        for e in range(t.index('{',o),len(t)):
            k+=(t[e]=='{')-(t[e]=='}')
            if k==0: break
        b=t[o:e+2]; print(f'// {p.relative_to(SRC)}:{t[:o].count(chr(10))+1}\n'+b[:9000]+('\n... cut, read the file' if len(b)>9000 else ''))
    if not H: print(f'no declaration of {s} in {SRC}/include; if you need it, add a small header (see the guide)')
    d=W().execute("select addr,state,file from fn where cls=? order by addr",(n,)).fetchall()
    if d: print('\nfunctions: '+', '.join(f"{x['addr']:x} {depth0(dem(x['addr'])).split('(')[0].split('::')[-1]}[{x['state']}]" for x in d)[:3500]); print('files: '+', '.join(sorted({x['file'] for x in d if x['file']})))
BAD=[(r'\b(asm|__asm__|goto)\b','{} is not allowed'),(r'\b([a-z]{1,3}Var\d+|local_[0-9a-f]+|param_\d+|in_[A-Z]{2,4}\w*|unaff_\w+|extraout_\w+|undefined\d*|[a-z]*Stack_[0-9a-f]+|uStack\w*|CONCAT\d+|SUB\d\d|LAB_\w+|code \*)\b','name left over from the drafting tool: {}'),(r'\b(?:e?[abcd]x|e[sd]i|e[bs]p|xmm\d)\b','register name: {}'),
 (r'\*\s*(?:\(|reinterpret_cast<|static_cast<)[^;(){}]*\*\s*[)>]\s*\(+\s*(?:\(|reinterpret_cast<)\s*(?:unsigned |signed )?(?:char|int|long|u?int\w*|uchar|byte|void)\s*\*?\s*[)>]\s*[^;]*?[+-]','raw offset access through casts ({}): use the field of the class, or add it to the header')]
def style(t):
    c=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S); c=re.sub(r'"(?:\\.|[^"\\\n])*"','""',c); e=[]
    for rx,m in BAD:
        q=re.search(rx,c)
        if q: e.append(f"line ~{c[:q.start()].count(chr(10))+1}: "+m.format(q.group(0).strip()[:70]))
    return e
class slot:
    N=15
    def __enter__(s):
        d=RAM/'slots'; d.mkdir(exist_ok=True); o=list(range(s.N))
        while True:
            random.shuffle(o)
            for i in o:
                s.f=open(d/str(i),'w')
                try: fcntl.flock(s.f,fcntl.LOCK_EX|fcntl.LOCK_NB); return s
                except OSError: s.f.close()
            time.sleep(.03)
    def __exit__(s,*a): s.f.close()
KN={0:'void',1:'bool/char',2:'short',3:'int/pointer',4:'64 bit',5:'float'}
def run(path,only=None):
    """tests every original function that the file defines -> [(addr,result,ret)]"""
    I=t9.info(); out=[]
    with slot():
        try: d,T=t9.objs(str(path),INC)
        except t9.LinkError as e: raise SystemExit('ERROR '+str(e))
        try:
            for n,rt in T.items():
                a=I['N2A'].get(n)
                if a is None or todo.cls(a) in('official library','std'): continue
                if a in I['W'] and not re.search(r'\b'+re.escape(depth0(dem(a)).split('(')[0].split('::')[-1].lstrip('~'))+r'(?!\w)',Path(path).read_text()): continue
                if only is not None and a not in only: continue
                if a in I['W'] and not W().execute('select 1 from fn where addr=?',(a,)).fetchone(): continue
                r=t9.testobj(a,d,rt)
                if r['verdict']=='ERROR' and n.startswith('__ZT'): continue   # a thunk that the compiler dropped again
                u=RET().get(str(a),[0,0,0])
                if r['verdict']=='FAIL' and rt in(1,2,3) and not u[0]+u[1] and any(': returns ' in x for x in r['fails']):
                    q=t9.testobj(a,d,0) # nobody is known to use the result, and in the original it may be whatever a register held
                    if q['verdict']=='PASS': r=q; r['void']=1
                if r['verdict'] in('PASS','NOINPUT') and rt==0 and u[0]+u[1]>0 and not n.endswith(('C1Ev','C2Ev')) and I['INF'][a]['ret']!=4 and not re.search(r'[CD][012]E',n): r={'verdict':'FAIL','fails':[f'declared void, but {u[0]+u[1]} of {u[2]} callers use the result'],'failed':1}
                if r['verdict'] in('PASS','NOINPUT') and rt!=5 and I['INF'][a]['fr'] and not re.search(r'[CD][012]E',n): r={'verdict':'FAIL','fails':['the original returns float or double'],'failed':1}
                out.append((a,r,rt))
        finally: t9.drop(d)
    if not out and only is None: raise SystemExit('ERROR the file defines no function of the original program. It defines: '+', '.join(list(T)[:10])+'\n(the symbol must match exactly: class, namespace, const and parameter types)')
    return out
def line(a,r,rt):
    g=r.get('gen') or {}; v=r['verdict']; s=f"{a:x} {depth0(dem(a)).split('(')[0][-60:]}: {v}"
    if v=='PASS': s+=f" ({g['inputs']} inputs, {g['covered']}/{g['blocks']} branches, returns {KN[rt]})"+(' - the result was not compared: no known caller uses it and the original does not set it as you do. If no path sets it on purpose, the function is void: correct the header, for a virtual one in the base class and all overrides' if r.get('void') else '')
    if v=='FAIL': s+=(f" with {r.get('opt','')}, {r['failed']} of {g.get('inputs','?')} inputs" if g else '')+''.join('\n     '+annotate(x) for x in r['fails'][:4])+('\n     no known caller uses the result: declare it void (correct the header too)' if any(': returns ' in x for x in r['fails']) and RET().get(str(a),[0,0,0])[2] and not sum(RET().get(str(a))[:2]) else '')
    if v=='ERROR': s+=' '+r['error'][:1500]
    if v=='NOINPUT': s+=' the tester has no inputs for this function: compare carefully with the machine code, then submit'
    return s
def annotate(x):
    I=t9.info(); L=_T.setdefault('lib',{v:k for k,v in I['D'].items()})
    def f(m):
        v=int(m[0],16)
        if v==t9.SELF: return '<itself>'
        return m[0]+(f' <{depth0(dem(v)).split("(")[0][-50:]}>' if v in I['F'] else f" <{I['stubs'][v]}>" if v in I['stubs'] else f' <{L[v]}>' if v in L else ' <virtual or pointer call>' if 0x80000000<=v<0x90000000 and 'call' in x else '')
    return re.sub(r'\b[0-9a-f]{8}\b',f,x)
def git(*a): return subprocess.run(['git','-C',str(SRC),'-c','user.name=decomp','-c','user.email=decomp@localhost',*a],capture_output=True,text=True)
def bytes_(path,A):
    import m9
    with slot(): return m9.match(path,INC[1],A)
def both(path,only=None):
    """bytes first; the slow behaviour test runs only for functions that are not identical -> [(addr,result,ret)], {addr: byte result}"""
    d=W(); t=Path(path).read_text(); I=t9.info(); S={}; st=quick.stamp(SRC/'include',Path(path).resolve().parent) if Path(path).resolve().parent!=SRC else quick.stamp(SRC/'include')
    fk='f|'+quick.h((str(Path(path).resolve()),t,st,sorted(only) if only is not None else 0,os.stat(m9.__file__).st_mtime_ns,os.stat(t9.__file__).st_mtime_ns)); v=quick.get(fk)
    if v: return v # neither the file nor a header changed since the last check
    try:
        rows={x[0] for x in d.execute('select addr from fn')}
        keep=lambda a:(only is None or a in only) and a in rows and todo.cls(a) not in('official library','std') and (a not in I['W'] or re.search(r'\b'+re.escape(depth0(dem(a)).split('(')[0].split('::')[-1].lstrip('~'))+r'(?!\w)',t))
        with slot(): M=m9.match(path,INC[1],None,keep=keep,guess=guess(d,path))
    except m9.GccError: M={}
    for a,m in M.items():
        if not m[0] or only is not None and a not in only or todo.cls(a) in('official library','std'): continue
        r=d.execute('select ret from fn where addr=?',(a,)).fetchone()
        if r is None or a in I['W'] and not re.search(r'\b'+re.escape(depth0(dem(a)).split('(')[0].split('::')[-1].lstrip('~'))+r'(?!\w)',t): continue
        S[a]=(a,{'verdict':'PASS'},r['ret'] or 0)
    if not M: o=run(path,only)
    else:
        w=lambda a:a in M and not M[a][0] and (only is None or a in only)
        X={a for a in M if w(a)}; o=list(S.values()); K={}
        for a in sorted(X): # behaviour: the same machine code behaves the same
            K[a]='b|%x|'%a+quick.h((M[a],st,re.findall(r'[^\n;{}]*\b'+re.escape(depth0(dem(a)).split('(')[0].split('::')[-1])+r'\s*\(',t)[:6])); v=quick.get(K[a])
            if v: o.append(v); X.discard(a)
        for x in (run(path,X) if X else []):
            o.append(x)
            if x[0] in K and x[1]['verdict']!='ERROR': quick.put(K[x[0]],x)
    o.sort(key=lambda x:x[0]); N=[x[0] for x in o if x[0] not in M]
    if N: M.update(bytes_(path,N))
    if not any(x[1]['verdict']=='ERROR' for x in o): quick.put(fk,(o,M))
    return o,M
def guess(d,path):
    """compiler options of the file = those of most functions stored from it"""
    try: rel=str(Path(path).resolve().relative_to(SRC))
    except ValueError: return None
    c=collections.Counter((*m9.options(a),*m9.pic_options(a)) for a, in d.execute('select addr from fn where file=?',(rel,))); return c.most_common(1)[0][0] if c else None
def nm(a):
    I=t9.info(); return depth0(dem(a)).split('(')[0][-50:] if a in I['F'] else I['stubs'].get(a,'')
def verdict(a,m,path,r=None):
    """one line on where this function stands: kind of difference, attempts, advice"""
    k,F=quick.kind(m,nm); n,best,since,same,last=quick.note(a,str(path),m[1],quick.h(m[2]),k); o=f"KIND: {k}"+''.join('; '+f for f in F)
    o+=f"\n     attempt {n}, best {100*best:.1f} %"+(f", now WORSE than your best" if m[1]<best-.002 else '')+(f"; same code as attempt {same}: this change had no effect" if same and not last else '')
    if since>=10: o+=f"\n     STOP: {since} attempts without a gain. Keep the best version, submit, one line in DONE.md, go on with the next function."
    elif k in quick.ADVICE: o+='\n     '+quick.ADVICE[k].replace('0xADDR',hex(a))
    return o,last
def check(path,fn=None):
    o,M=both(path,set(addrs(fn)) if fn else None); same=[x[0] for x in o if M[x[0]][0]]; quiet=0
    if same: print(f"BYTES IDENTICAL - finished ({len(same)}): "+(', '.join(f"{a:x} {nm(a).split('::')[-1]}" for a in same[:40]))+(' ...' if len(same)>40 else ''))
    for x in o:
        a=x[0]; m=M[a]
        if m[0]: continue
        v,last=verdict(a,m,path)
        if last and not fn and len(o)-len(same)>1: quiet+=1; print(f"{a:x} {nm(a)}: {100*m[1]:.1f} %, unchanged since your last check, {v.split(chr(10))[0][:150]}"); continue
        print(line(*x)+'\n     '+v+'\n     '+m9.text(m,24 if fn else 16 if len(o)-len(same)<4 else 10))
    if quiet: print(f'({quiet} unchanged ones are shown in short: nine check {path} 0xADDR prints one in full)')
    print(f"-- {sum(M[x[0]][0] for x in o)} of {len(o)} functions are byte for byte the original")
    e=style(Path(path).read_text())
    if e: print('style, blocks a submit:\n  '+'\n  '.join(e))
def submit(path,ag):
    p=Path(path).resolve(); t=p.read_text()
    if SRC not in p.parents or (SRC/'include') in p.parents: raise SystemExit(f'REJECTED: the file must be under {SRC}, not in include')
    e=style(t)
    if e: raise SystemExit('REJECTED, style:\n  '+'\n  '.join(e))
    d=W(); rel=str(p.relative_to(SRC)); n=0; bad=0; same_n=0
    o,M=both(p)
    x=next((m[2] for m in M.values() if isinstance(m[2],str) and m[2].startswith('does not compile')),None)
    if x: raise SystemExit('REJECTED, '+x+'\nThe original compiler knows C++98 only: no auto, lambdas, brace initialisation, range for, move, in-class member values.')
    for a,r,rt in o:
        same,q,w9=M[a]; v='PASS' if same else r['verdict']; g=r.get('gen') or {}; w=d.execute('select * from fn where addr=?',(a,)).fetchone()
        if w is None: continue
        if w['agent'] not in(None,ag) and w['state'] in('claimed','pass','partial','untested') and w['file']!=rel and time.time()-(w['at'] or 0)<LEASE and v!='FAIL': print(f"{a:x} belongs to {w['agent']}: not stored"); continue
        if not same: verdict(a,M[a],p)
        if v in('FAIL','ERROR'): bad+=1; print(line(a,r,rt)); d.execute('update fn set tries=tries+1 where addr=?',(a,)); continue
        st='pass' if same else state(v,g); same_n+=same
        d.execute('update fn set state=?,agent=?,file=?,ret=?,cov=?,bm=?,why=null,at=? where addr=?',(st,ag,rel,rt,json.dumps({k:g.get(k) for k in('inputs','blocks','covered','mutants','killed')}),1.0 if same else min(q,.999),time.time(),a)); ev(d,ag,'submit',a,st+(' bytes' if same else '')); n+=1
    with open(R/'tools/git.lock','w') as l: fcntl.flock(l,2); git('add','-A','--',rel,'include'); git('commit','-q','-m',f'{rel}: {n} functions')
    print(f'STORED {n} functions, {same_n} of them byte for byte'+(f', {bad} NOT stored (see above): repair or skip them' if bad else ''))
def body(t,head):
    """(start, end) of the function definition in t whose head (up to the closing bracket of the parameters) is the same but for spaces"""
    i=head.index('('); k=0
    for j in range(i,len(head)):
        k+=(head[j]=='(')-(head[j]==')')
        if not k: break
    w=re.findall(r'\w+|[^\w\s]',head[:j+1]); q=re.search(r'(?m)^[ \t]*'+r'\s*'.join(map(re.escape,w))+r'(?=[^;{]*\{)',t)
    if not q: raise SystemExit('ERROR no definition with this head in the file: '+' '.join(head[:j+1].split())[:160])
    k=0; e=t.index('{',q.end())
    for m in re.finditer(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|//[^\n]*|/\*.*?\*/|[{}]',t[e:],re.S):
        k+=(m[0]=='{')-(m[0]=='}')
        if not k and m[0]=='}': return q.start(),e+m.end()
    raise SystemExit('ERROR braces do not close')
def _try(j):
    n,p,a,x,st=j
    try: r=m9.match(p,INC[1],[a],x,starts=st)[a]
    except Exception as e: r=(False,0.0,str(e)[:300])
    return n,r
def tryv(path,fn,vf,keep=False):
    """many versions of one function at the same time"""
    import multiprocessing,tempfile,shutil
    p=Path(path).resolve(); t=p.read_text(); a=addrs(fn)[0]; T=(sys.stdin if vf=='-' else open(vf)).read(); B=re.split(r'(?m)^//// *(.*)$',T); V=[('as it is',t)]
    if len(B)<3: raise SystemExit('ERROR no variants. Every variant starts with a line "//// name". Then either the whole function, or blocks\n<<<<\nold lines\n====\nnew lines\n>>>>')
    for n,b in zip(B[1::2],B[2::2]):
        R=re.findall(r'(?ms)^<<<<[^\n]*\n(.*?)^====[^\n]*\n(.*?)^>>>>[^\n]*$',b); u=t; n=n.strip()[:44] or f'variant {len(V)}'
        try:
            if R:
                for x,y in R:
                    if u.count(x)!=1: raise SystemExit(f'ERROR old lines found {u.count(x)} times instead of once')
                    u=u.replace(x,y)
            else: i,e=body(u,b.strip()); u=u[:i]+b.strip()+u[e:]
            V.append((n,u))
        except (SystemExit,ValueError) as e: print(f'{n}: {e}')
    if len(V)>41: print(f'only the first 40 of {len(V)-1} variants'); V=V[:41]
    d=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); x=('-I'+str(p.parent),); J=[]
    try:
        for i,(n,u) in enumerate(V): os.mkdir(f'{d}/{i}'); open(f'{d}/{i}/{p.name}','w').write(u); J.append((i,f'{d}/{i}/{p.name}',a,x,(0,)))
        m9.tree(INC[1])
        with slot(),multiprocessing.get_context('fork').Pool(min(len(J),max(2,(os.cpu_count() or 4)//2))) as q:
            O=dict(q.imap_unordered(_try,J)); G={}
            for i in sorted(O): G.setdefault(quick.h(O[i][2]) if not O[i][0] else 'identical',[]).append(i)
            top=sorted(G.values(),key=lambda L:-O[L[0]][1])[:4]; Z=[J[L[0]][:4]+(m9.STARTS,) for L in top if not O[L[0]][0] and O[L[0]][1]>.8]
            for i,r in q.imap_unordered(_try,Z):
                for k in next(L for L in top if L[0]==i): O[k]=r
        for L in sorted(G.values(),key=lambda L:-O[L[0]][1]):
            r=O[L[0]]; k,_=quick.kind(r,nm); print(f"{'IDENTICAL' if r[0] else '%6.2f %%'%(100*r[1])}  {' = '.join(V[i][0] for i in L)}   [{k}]"+(' '+r[2][:200] if isinstance(r[2],str) else ''))
            if 0 not in L: quick.note(a,str(p),r[1],quick.h(r[2]),k)
        b=max(O,key=lambda i:(O[i][0],O[i][1],-i)); 
        if O[b][:2]>O[0][:2]:
            if keep and p.read_text()==t: p.write_text(V[b][1]); print(f'-> "{V[b][0]}" is now in {p.name}; submit it')
            else: print(f'-> best: "{V[b][0]}" (add --keep and it is written to the file)')
        else: print('-> nothing better than the present text')
        if not O[b][0]: print(verdict(a,O[b],p)[0]+'\n'+m9.text(O[b],16))
    finally: shutil.rmtree(d,ignore_errors=True)
def pend(d,ag):
    u=d.execute("select * from unit where state='claimed' and agent=?",(ag,)).fetchone()
    return u,(d.execute("select * from fn where unit=? and state in('open','claimed') order by addr",(u['unit'],)).fetchall() if u else [])
def brief(d,u,fs):
    I=t9.info(); print(f"UNIT {u['unit']}: write these {len(fs)} functions into {SRC/u['file']}"+(' (the file exists already: add to it)' if (SRC/u['file']).exists() else ''))
    for f in fs: a=f['addr']; print(f"  {a:x}  {I['NEXT'][a]-a:5d} bytes  {dem(a)}"+(f"\n         note: {f['why'][:330]}" if f['why'] else ''))
    print('next: nine class '+(u['cls'] or '-')+' ; nine show '+' '.join(f"{f['addr']:x}" for f in fs[:14]))
def claim(ag,tier):
    if (R/'STOP').exists(): print('STOP: no more work now. End your task with a two-line report.'); return
    d=W(); u,fs=pend(d,ag)
    if u and fs: d.execute('update unit set at=? where unit=?',(time.time(),u['unit'])); print('You still have an open unit.'); brief(d,u,fs); return
    if u: d.execute("update unit set state='done' where unit=?",(u['unit'],))
    d.execute('begin immediate')
    try:
        for x in d.execute("select unit from unit where state='claimed' and at<?",(time.time()-LEASE,)).fetchall():
            d.execute("update unit set state='open',agent=null where unit=?",(x['unit'],)); d.execute("update fn set state='open',agent=null where unit=? and state='claimed'",(x['unit'],))
        u=None
        last=d.execute("select cls from unit where agent=? order by at desc limit 1",(ag,)).fetchone()
        for t in TIERS[TIERS.index(tier)::-1]:
            if last: u=d.execute("select * from unit where state='open' and tier=? and cls=? order by prio limit 1",(t,last['cls'])).fetchone()
            u=u or d.execute("select * from unit where state='open' and tier=? and cls not in(select cls from unit where state='claimed' and cls!='') order by prio limit 1",(t,)).fetchone() or d.execute("select * from unit where state='open' and tier=? order by prio limit 1",(t,)).fetchone()
            if u: break
        if u: d.execute("update unit set state='claimed',agent=?,at=? where unit=?",(ag,time.time(),u['unit'])); d.execute("update fn set state='claimed',agent=?,at=? where unit=? and state='open'",(ag,time.time(),u['unit'])); ev(d,ag,'claim',None,u['unit'])
        d.execute('commit')
    except BaseException: d.execute('rollback'); raise
    if not u: print('No unit left for this tier. End your task with a two-line report.'); return
    brief(d,u,d.execute("select * from fn where unit=? and state='claimed' order by addr",(u['unit'],)).fetchall())
def done(ag):
    d=W(); u,fs=pend(d,ag)
    if not u: print('no open unit; nine claim'); return
    if fs: print('NOT DONE: neither stored nor skipped: '+', '.join(f"{f['addr']:x} {depth0(dem(f['addr'])).split('(')[0]}" for f in fs)); return
    d.execute("update unit set state='done',at=? where unit=?",(time.time(),u['unit'])); ev(d,ag,'done',None,u['unit']); print('unit finished. Next: nine claim')
def reopen(d,A,why):
    """back into the queue; the unit too, unless somebody is working on it"""
    for a in A:
        w=d.execute("select * from fn where addr=?",(a,)).fetchone()
        if not w or w['state'] in('open','claimed'): continue
        d.execute("update fn set state='open',agent=null,why=?,at=? where addr=?",(why[:600],time.time(),a)); d.execute("update unit set state='open',agent=null where unit=? and state='done'",(w['unit'],)); ev(d,'lead','reopen',a,why)
def audit1(f):
    A=[r['addr'] for r in W().execute("select addr from fn where file=? and state in('pass','partial','untested')",(f,))]
    try: M=bytes_(SRC/f,A)
    except Exception as e: M={}
    X={a for a in A if not(a in M and M[a][0])}
    try: return f,[(a,r['verdict'],r.get('gen') or {},(r.get('fails') or [r.get('error','')])[0][:300],rt) for a,r,rt in (run(SRC/f,X) if X else [])],'',M
    except SystemExit as e: return f,[],str(e)[:1500],M
def audit(files):
    """tests every stored function again, with the headers and inputs of now"""
    from multiprocessing import Pool
    if (RAM/'guard/src/include/all.h').exists(): INC[1]=str(RAM/'guard/src/include')      # the headers that passed the guard, not somebody's half-done edit
    d=W(); F=files or [r['file'] for r in d.execute("select distinct file from fn where state in('pass','partial','untested')")]; C=collections.Counter()
    with Pool(8) as p:
        for f,L,err,M in p.imap_unordered(audit1,F):
            H={a:x for a,*x in L}
            for w in d.execute("select * from fn where file=? and state in('pass','partial','untested')",(f,)).fetchall():
                a=w['addr']; x=H.get(a,('ERROR',{},err or 'not defined in the file any more',0))
                m=M.get(a)
                if m: d.execute('update fn set bm=? where addr=?',(1.0 if m[0] else min(m[1],.999),a)); C['identical']+=m[0]
                if m and m[0]: d.execute("update fn set state='pass' where addr=?",(a,)); C['pass']+=1; continue
                if x[0] in('FAIL','ERROR'): C['broken']+=1; print(f"{f} {a:x} {depth0(dem(a)).split('(')[0]}: {x[0]} {x[2][:400]}"); reopen(d,[a],f"was stored in {f}, but fails with the headers of now: {x[2]}"); continue
                g=x[1]; st=state(x[0],g); C[st]+=1
                if st!=w['state']: C[w['state']+' -> '+st]+=1
                d.execute('update fn set state=?,cov=? where addr=? and at=?',(st,json.dumps({k:g.get(k) for k in('inputs','blocks','covered','mutants','killed')}),a,w['at']))
    print(dict(C))
def state(v,g): return 'untested' if v=='NOINPUT' else 'pass' if g['covered']==g['blocks'] and (g['killed']>=.6*g['mutants'] or g['mutants']<6) else 'partial'
def status():
    d=W(); T=d.execute('select count(*),sum(size) from fn').fetchone(); print(f'functions to write: {T[0]}, {T[1]} bytes')
    for r in d.execute("select state,count(*) n,sum(size) z from fn group by state order by 2 desc"): print(f"  {r['state']:9} {r['n']:6} {100*r['n']/T[0]:5.1f} %   {r['z']:9} bytes {100*r['z']/T[1]:5.1f} %")
    r=d.execute("select count(*),sum(size) from fn where bm=1 and state='pass'").fetchone(); print(f'  byte for byte: {r[0]} functions, {r[1]} bytes')
    print('open units: '+', '.join(f"{r['tier']} {r['n']}" for r in d.execute("select tier,count(*) n from unit where state='open' group by tier")))
    n=time.time(); print('last hour: '+str(d.execute("select count(distinct addr) from ev where what='submit' and at>?",(n-3600,)).fetchone()[0])+' functions; last 10 min: '+str(d.execute("select count(distinct addr) from ev where what='submit' and at>?",(n-600,)).fetchone()[0])+'; agents active: '+str(d.execute("select count(distinct agent) from ev where at>?",(n-1200,)).fetchone()[0]))
def refs(x):
    I=t9.info()
    try: A=addrs(x)
    except SystemExit:
        v=I['D'].get(x) or (int(x,16) if re.fullmatch(r'(0x)?[0-9a-f]+',x) else 0); U=[a for a in I['A'] if any(g==v for g,_ in I['INF'][a]['glob'])]; print(f'{len(U)} users of {x}:'); [print(f'  {a:x} {dem(a)[:130]}') for a in U[:60]]; return
    for a in A:
        U=[b for b in I['A'] if a in {t for t,*_ in I['INF'][b]['sites'].values()} or a in I['INF'][b]['tail']]; print(f'{len(U)} callers of {a:x} {dem(a)}:'); [print(f'  {b:x} {dem(b)[:130]}') for b in U[:60]]
def build(reset=False):
    """units: functions of one class and one difficulty, neighbours together"""
    I=t9.info(); d=W(); X=collections.defaultdict(list); have={r['addr'] for r in d.execute('select addr from fn')}
    for a in I['A']:
        if a in have: continue
        c=todo.cls(a); s=dem(a)
        if c=='own' or (c=='template/inline' and '<' not in re.sub(r'operator\s*<+=?','',s) ): X[(qual(a),)].append(a)
    d.execute('begin')
    for (c,),L in sorted(X.items()):
        for t in TIERS:
            z=lambda a:I['NEXT'][a]-a; G=[a for a in sorted(L) if (0 if z(a)<350 else 1 if z(a)<1300 else 2)==TIERS.index(t)]; mx=(14,2600) if t=='easy' else (6,4500) if t=='medium' else (2,6500); U=[]
            for a in G:
                if not U or len(U[-1])>=mx[0] or sum(map(z,U[-1]))+z(a)>mx[1] or (not c and a-U[-1][-1]>0x3000): U.append([])
                U[-1].append(a)
            for i,u in enumerate(U):
                b=re.sub(r'[^\w:]','_',c).replace('::','/') if c else f'free/at_{u[0]:06x}'; f=b+('' if t=='easy' and len(U)==1 and c else f"_{t[0]}{i+1}" if c else '')+'.cpp'
                n=f'{c or "free"}#{t[0]}{i+1}' if c else f'free#{u[0]:x}{t[0]}'; pr=random.random()+(0 if c and not c.startswith(('glitch','gameswf','vox')) else 1)
                d.execute('insert or ignore into unit(unit,cls,tier,prio,size,n,file) values(?,?,?,?,?,?,?)',(n,c,t,pr,sum(map(z,u)),len(u),f)); d.executemany('insert or ignore into fn(addr,unit,cls,size) values(?,?,?,?)',[(a,n,c,z(a)) for a in u])
    d.execute('commit'); status()
def main():
    p=argparse.ArgumentParser(add_help=False); p.add_argument('cmd',nargs='?'); p.add_argument('x',nargs='*'); p.add_argument('--agent'); p.add_argument('--tier',default='easy',choices=TIERS); p.add_argument('--why',default=''); p.add_argument('-v',action='store_true'); p.add_argument('--keep',action='store_true'); o=p.parse_args(); c=o.cmd; x=o.x
    if c in('claim','submit','skip','done') and not o.agent: raise SystemExit('--agent NAME is missing')
    if c=='claim' and o.agent.startswith('ds'):
        raise SystemExit('Your work is complete. Another process takes the remaining units. End your turn now with one short line; do not claim again.')
    if c=='claim': claim(o.agent,o.tier)
    elif c=='show':
        A=[]
        for y in x:
            try: A+=addrs(y)
            except SystemExit: pass
        _T['typed']=typed.get(A[:24]) if A else {}; [show(y,o.v) for y in x]
    elif c=='class': [kls(y) for y in x]
    elif c=='check': check(x[0],x[1] if len(x)>1 else None)
    elif c=='try': tryv(x[0],x[1],x[2] if len(x)>2 else '-',o.keep)
    elif c=='submit': [submit(y,o.agent) for y in x]
    elif c=='done': done(o.agent)
    elif c=='status': status()
    elif c=='asm': [print(asm(a)) for y in x for a in addrs(y)]
    elif c=='draft': [print(draft(a)[0]) for y in x for a in addrs(y)]
    elif c=='refs': [refs(y) for y in x]
    elif c=='find': m=[a for a in t9.info()['A'] if all(y.lower() in dem(a).lower() for y in x)]; print(f'{len(m)} functions'); [print(f'  {a:x} {dem(a)[:170]}') for a in m[:50]]
    elif c=='skip':
        d=W()
        if len(o.why)<15: raise SystemExit('--why needs the exact reason')
        for y in x:
            for a in addrs(y): d.execute("update fn set state='skipped',why=?,at=? where addr=? and state in('open','claimed')",(o.why[:600],time.time(),a)); ev(d,o.agent,'skip',a,o.why); print(f'{a:x} skipped')
    elif c=='name':
        if len(x)!=2 or '::' not in x[0] or not re.fullmatch(r'\w+',x[1]) or len(o.why)<8: raise SystemExit('nine name Class::m_1C m_ammoCount --why "evidence"')
        W().execute('insert into fieldname values(?,?,?,?,?)',(time.time(),o.agent,x[0],x[1],o.why[:300])); print('noted; keep using the present name in the code')
    elif c=='build': build()
    elif c=='audit': audit(x)
    elif c=='reopen': reopen(W(),[a for y in x for a in addrs(y)],o.why)
    else: print(__doc__)
if __name__=='__main__': main()
