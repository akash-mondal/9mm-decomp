"""typed.py: drafts with the real class layouts. Turns the headers of now (src/include) into C types and signatures and gives them to the
Kuna decompiler, so that a draft says this->m_ammo and object->vt->Update(object) instead of offsets.
  typed.py build            read the headers again (seconds), result /dev/shm/9mm/typed.pkl
  typed.py show ADDR...     drafts"""
import sys,os,re,json,pickle,subprocess,collections,time,tempfile
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,todo
R=t9.R; OUT="/dev/shm/9mm/typed.pkl"; KUNA=R+"/kuna/kuna-v1.1025-linux-x86_64-musl/kuna"; GAME=R+"/game/9mm"; INC=R+"/src/include"
BASE={"void":"void","bool":"_Bool","_Bool":"_Bool","char":"char","signed char":"signed char","unsigned char":"unsigned char","short":"short","unsigned short":"unsigned short","int":"int","unsigned int":"unsigned int","unsigned":"unsigned int","long":"int","unsigned long":"unsigned int","long long":"long long","unsigned long long":"unsigned long long","float":"float","double":"double","wchar_t":"int","size_t":"unsigned int"}
def strip(s): return re.sub(r"\b(struct|class|union|enum|const|volatile)\b ?","",s).replace("  "," ").strip()
def cut(s,i):
    """end of the <...> that starts at i"""
    k=0
    for j in range(i,len(s)):
        k+=(s[j]=="<")-(s[j]==">")
        if k==0: return j+1
    return len(s)
def noalloc(s):
    while True:
        m=re.search(r", ?(std::(allocator|char_traits|less)|glitch::core::SAllocator|vox::SAllocator|boost::hash|std::equal_to)<",s)
        if not m: return s
        s=s[:m.start()]+s[cut(s,m.end()-1):]
def sid(s):
    s=noalloc(strip(s)); s=s.replace("(anonymous namespace)","anon").replace("*","p").replace("&","r"); s=re.sub(r"\bstd::","",s)
    s=s.replace("::","__") if "<" not in s else s
    return re.sub(r"_+$","",re.sub(r"[^A-Za-z0-9_]+","_",s))[:90]
def split(s):
    """top level commas"""
    o=[]; k=0; c=""
    for x in s:
        k+=(x in "<([")-(x in ">)]")
        if x=="," and k==0: o.append(c.strip()); c=""
        else: c+=x
    return o+[c.strip()] if c.strip() else o
def norm(s): return re.sub(r"\s*([<>,*&])\s*",r"\1",strip(s))
SZ={"char":1,"signed char":1,"unsigned char":1,"_Bool":1,"short":2,"unsigned short":2,"long long":8,"unsigned long long":8,"double":8}
def join(t,n): return t+("" if t.endswith("*") else " ")+n
def build():
    t=time.time(); d=tempfile.mkdtemp(dir="/dev/shm/9mm")
    open(d+"/a.cpp","w").write('#include "all.h"\n#include "functions.h"\n#include "globals.h"\n')
    r=subprocess.run(t9.CC+["-fsyntax-only","-ferror-limit=0","-Xclang","-fdump-record-layouts","-I",INC,d+"/a.cpp"],capture_output=True,text=True); t9.drop(d); errs=r.stderr.count('error:')
    REC={}
    for blk in r.stdout.split("*** Dumping AST Record Layout\n")[1:]:
        L=[]; size=0
        for l in blk.split("\n"):
            m=re.match(r"\s*(\d+)(:[\d-]+)? \|( +)(.*)$",l)
            if m: L.append((int(m[1]),(len(m[3])-1)//2,m[4],bool(m[2])))
            m=re.search(r"sizeof=(\d+)",l)
            if m: size=int(m[1])
        if L: REC.setdefault(norm(L[0][2]),(strip(L[0][2]),size,L))
    last=collections.defaultdict(set)
    for n in REC: last[re.sub(r"<.*","",n).split("::")[-1]+(n[n.index("<"):] if "<" in n else "")].add(n)
    def find(t,scope=""):
        n=norm(t)
        if n in REC: return n
        p=norm(scope).split("::") if "<" not in scope else []
        while p:
            q="::".join(p)+"::"+n
            if q in REC: return q
            p.pop()
        c=last.get(n.split("::")[-1] if "<" not in n else n)
        if c and len(c)==1:
            c=next(iter(c))
            if "::" not in n or c.endswith("::"+n): return c
        return None
    def cty(t,scope=""):
        """C spelling of a C++ type; references are pointers. None: passed by value and unknown"""
        t=re.sub(r"\b(const|volatile)\b","",t).strip(); st=0
        if "(" in t.replace("(anonymous namespace)",""): return "void *"
        while t and t[-1] in "*&": st+=1; t=t[:-1].strip()
        b=strip(t)
        if b in BASE: x=BASE[b]
        else:
            f=find(b,scope); x="struct "+sid(REC[f][0]) if f else "int" if re.match(r"(?:.*::)?E[A-Z_]",b) and not st else None
            if x is None:
                if not st: return None
                x="void"
        return x+" "+"*"*st if st else x
    VT=json.load(open(R+"/ghidra/vtables.json")); vn={norm(c):v for c,v in VT.items()}
    def mname(s):
        s=re.sub(r"<[^()]*>","",s.split("(")[0]).split("::")[-1]; return re.sub(r"\W","_",s.replace("~","dtor_"))
    def fields(L,i,lev,scope,pre=""):
        """what lies below line i, as C declarations"""
        o=[]; j=i+1
        while j<len(L) and L[j][1]>lev:
            off,l,tx,bit=L[j]; e=j+1
            while e<len(L) and L[e][1]>l: e+=1
            if tx.endswith("(empty)") or bit: j=e; continue
            if tx.endswith("vtable pointer)"): o.append((off,4,"@vt","vt" if off==0 else f"vt_{off:X}"))
            elif tx.endswith("base)"): o+=fields(L,j,l,scope,pre)
            else:
                m=re.match(r"(.*[\s*&\])>])(\w+)$",tx)
                if m:
                    ty,n=m[1].strip(),pre+m[2]; ar=re.search(r"((?:\[\d+\])+)$",ty); a=ar[1] if ar else ""; ty=ty[:ar.start()].strip() if ar else ty
                    f=find(ty,scope) if ty[-1] not in "*&" else None
                    if f and REC[f][1]: o.append((off,REC[f][1],"struct "+sid(REC[f][0]),n+a))
                    else:
                        x=cty(ty,scope)
                        if x: o.append((off,0,x,n+a))
                        elif e>j+1: o+=fields(L,j,l,scope,n+"__")
            j=e
        return o
    def decl(k):
        n,size,L=REC[k]; I=sid(n); o=[]; at=0; seen=collections.Counter(); deps=set()
        for off,z,ty,nm in sorted(fields(L,0,0,n),key=lambda x:x[0]):
            if off<at: continue
            if ty=="@vt": ty=f"struct {I}_vtbl *" if off==0 and k in vn else "void **"; z=4
            if not z: z=4 if "*" in ty else SZ.get(ty,4)
            for q in re.findall(r"\[(\d+)\]",nm): z*=int(q)
            if z==0: continue
            if off>at: o.append(f"char gap_{at:X}[{off-at}];")
            b=re.match(r"\w+",nm)[0]; seen[b]+=1
            if seen[b]>1: nm=b+f"_{off:X}"+nm[len(b):]
            o.append(join(ty,nm)+";"); at=off+z; m=re.match(r"struct (\w+)",ty)
            if m: deps.add((m[1],"*" not in ty))
        if at<size: o.append(f"char gap_{at:X}[{size-at}];")
        return I,size,f'typedef _Pragma("pack(push, 1)") struct {I} {{ {" ".join(o)} }} {I};',deps
    DEF={}; CPP={}; VA={}
    for k in REC:
        if 0<REC[k][1]<4000000:
            I,size,s,dp=decl(k); DEF.setdefault(I,(size,s,dp)); CPP.setdefault(I,REC[k][0])
    # the address comment behind a declaration in the headers gives the result type
    RT={}; G={}
    for p,_,fs in os.walk(INC):
        for f in fs:
            for l in open(p+"/"+f,errors="replace"):
                m=re.match(r"\s*((?:virtual |static |inline |extern |explicit |HEADER_INLINE |FORCE_INLINE )*)(.*?)(operator[^(]*|~?\b\w+)\((.*)// (?:slot \+0x\w+ )?(0x[0-9a-f]+)",l)
                if m: RT[int(m[5],16)]=(m[1],m[2].strip()); continue
                m=re.match(r"\s*(static|extern) (.*?)(\w+)((?:\[\d+\])*)(?: __asm\S*)?; // (0x[0-9a-f]+)(.*)",l)
                if m and "type not known" not in m[6] and (y:=cty(m[2].strip(),f[:-2])): G[int(m[5],16)]=(y,(f[:-2]+"_" if m[1]=="static" else "")+m[3],m[4])
    I_=t9.info(); SIG={}
    for a in I_["A"]:
        s=todo.FN.get(a) or I_["F"][a][0]; sy=I_["F"][a][0]
        if "(" not in s or s.startswith(("-[","+[","non-virtual","virtual thunk")): continue
        k=0; i=0
        for i,x in enumerate(s):
            k+=(x=="<")-(x==">")
            if x=="(" and k<=0 and not s.startswith("(anonymous namespace)",i): break
        q=s[:i]; j=s.rindex(")"); par=split(s[i+1:j])
        if "operator" not in q and "<" not in q: q=q.split(" ")[-1]
        k=0; at=-1
        for n in range(len(q)-1):
            k+=(q[n]=="<")-(q[n]==">")
            if k==0 and q[n:n+2]=="::": at=n
        c=q[:at] if at>0 else ""; f=find(c) if c else None; r=RT.get(a); P=[]; ok=True; rt=r[1] if r else ""
        ctor=bool(re.search(r"[CD][012]E",sy)) and not rt
        x="void" if ctor else cty(rt,c) if rt and rt!="UnknownRet" else "float" if I_["INF"][a]["fr"] else "int"
        if I_["INF"][a]["ret"]==4: g=find(rt,c) if rt else None; P.append(("struct "+sid(REC[g][0])+" *" if g else "void *")+"result"); x="void"
        x=x or "int"
        if f and not (r and "static" in r[0]) and (r or ctor or "const" in s[j:] or "<" in c): P.append("struct "+sid(REC[f][0])+" *this")
        elif "<" in c and not r: P.append("void *this")
        elif f and not r: ok=False
        for n,ty in enumerate(par):
            if ty in("void",""): continue
            y="..." if ty=="..." else cty(ty,c)
            if y is None: ok=False; break
            P.append(y if y=="..." else join(y,f"a{n+1}"))
        if ok: SIG[a]=(x,re.sub(r"\W+","_",re.sub(r"<.*?>","",q).replace("~","dtor_")),P)
    VD={}
    for k,v in vn.items():
        if k not in REC: continue
        I=sid(REC[k][0]); sl={o:(a,s) for o,a,s in v["slots"]}; b=[]; seen=collections.Counter()
        for o in range(0,max(sl)+4 if sl else 0,4):
            a,s=sl.get(o,(0,"")); n=mname(s) if a else f"pure_{o:X}"; seen[n]+=1; n=n if seen[n]==1 else f"{n}_{o:X}"; g=SIG.get(a)
            b.append(join(g[0],f"(*{n})({', '.join(g[2])});") if g and any(z.endswith("*this") for z in g[2]) else f"int (*{n})();")
        if b: VA[I]={o:sl[o][0] for o in sl}
        if b: VD[I]=f"typedef struct {I}_vtbl {{ {' '.join(b)} }} {I}_vtbl;"
    pickle.dump({"def":DEF,"vt":VD,"sig":SIG,"glob":G,"cpp":CPP,"vta":VA,"at":time.time()},open(OUT+".tmp","wb")); os.rename(OUT+".tmp",OUT)
    return f"{len(REC)} layouts, {len(DEF)} types, {len(VD)} virtual tables, {len(SIG)} signatures, {len(G)} globals, {time.time()-t:.1f} s; compiler errors: {errs}"
_C=[0,None]
def data():
    m=os.stat(OUT).st_mtime_ns
    if _C[0]!=m: _C[:]=[m,pickle.load(open(OUT,"rb"))]
    return _C[1]
def facts(A):
    """the directives for these functions: signatures of them and of what they call, globals, and the types these reach"""
    D=data(); I=t9.info(); S=set(A); GL=set(); want={}; q=collections.deque(); P=[]
    for a in A:
        X=I["INF"][a]; S|={t for t,*_ in X["sites"].values() if t}|{t for t in X["tail"] if t}; GL|={v for v,k in X["glob"]}
    def need(s,dep):
        for n in re.findall(r"struct (\w+)",s):
            if want.get(n,99)>dep: want[n]=dep; q.append((n,dep))
    for a in sorted(S):
        g=D["sig"].get(a)
        if g: P.append(f"prototype 0x{a:x} {join(g[0],g[1])}({', '.join(g[2]) or 'void'})"); need(P[-1],0 if a in A else 1)
    for v in sorted(GL): # pointer slots in the data segment: named after what they point to
        g=D["glob"].get(int.from_bytes(I["real"][v-0x1000:v-0xffc],"little")) if 0x514000<=v<0x516000 else None
        if g and not g[2]: P.append(f"data 0x{v:x} {join(g[0],'*')}ptr_{g[1]}"); need(P[-1],0)
    for v in sorted(GL|{int.from_bytes(I["real"][v-0x1000:v-0xffc],"little") for v in GL if 0x514000<=v<0x516000}):
        g=D["glob"].get(v)
        if g: P.append(f"data 0x{v:x} {join(g[0],g[1])}{g[2]}"); need(P[-1],0)
    done={}; vts=set()
    while q:
        n,dep=q.popleft()
        if want[n]<dep: continue
        d=D["def"].get(n)
        if not d or (n not in done and len(done)>260): continue
        done[n]=d
        for x,byval in d[2]:
            if byval or dep<2: need("struct "+x,dep if byval else dep+1)
        if n in D["vt"] and dep<=2: vts.add(n); need(" ".join(re.findall(r"struct \w+",D["vt"][n])),dep+2) if dep<1 else None
    order=[]; mark=set()
    def visit(n): # members by value first
        if n in mark: return
        mark.add(n)
        for x,byval in sorted(done[n][2] if n in done else D["def"][n][2]):
            if byval and x in D["def"]: done.setdefault(x,D["def"][x]); visit(x)
        order.append(n)
    for n in list(done): visit(n)
    T=[done[n][1] for n in order]+[D["vt"][n] for n in sorted(vts)]
    F=sorted(set(re.findall(r"struct (\w+)"," ".join(P+T))))
    return [f"typedef struct {n};" for n in F]+T+P
def drafts(A,secs=40):
    d=tempfile.mkdtemp(dir="/dev/shm/9mm")
    try:
        open(d+"/f","w").write("\n".join(facts(A))+"\n")
        r=subprocess.run([KUNA,"decompile-all",GAME,"--jobs","1"]+[x for a in A for x in("--addr",hex(a))]+["--assert","@"+d+"/f"],capture_output=True,text=True,timeout=secs,env={"PATH":"/usr/bin:/bin","HOME":d})
        return r.stdout,r.stderr
    finally: t9.drop(d)
def slots(c):
    """names the virtual functions behind calls that are still written with an offset"""
    D=data()
    def f(m):
        t=D["vt"].get(m[2]); n=re.findall(r"\(\*(\w+)\)\(",t)[int(m[3],0)//4:][:1] if t else 0
        return m[0]+(f" /* virtual {m[2]}::{n[0]} */ " if n else "")
    return re.sub(r"(\(\*\*\([^;]*?\(\*\*\)\((\w+) \*[^;]*?\+ (0x[0-9a-f]+|\d+)\)\))",f,c)
def get(A):
    """{address: draft}; reads the headers again in the background when they are newer"""
    import fcntl
    try: new=max(os.stat(p).st_mtime for p,_,_ in os.walk(INC)); at=os.stat(OUT).st_mtime
    except OSError: new=1; at=0
    if new>at and time.time()-at>45 and not os.environ.get("ROUND") and os.fork()==0:
        try:
            os.setsid(); n=os.open("/dev/null",os.O_RDWR); [os.dup2(n,i) for i in(0,1,2)]
            with open(OUT+".lock","w") as l: fcntl.flock(l,fcntl.LOCK_EX|fcntl.LOCK_NB); build()
        finally: os._exit(0)
    if not at: return {}
    try: o,_=drafts(A)
    except Exception:
        if len(A)==1:
            try: o,_=drafts(A,240)
            except Exception: return {}
        else:
            o=''; h=len(A)//2; r=get(A[:h]); r.update(get(A[h:])); return r
    R={}
    for m in re.finditer(r"^// Function: .*? @ 0x([0-9a-f]+)\n(.*?)(?=^// Function: |\Z)",o,re.M|re.S): R[int(m[1],16)]=slots(re.sub(r"; // (?:e?[a-ds][xilh]|e[bs]p|stack - 0x[0-9a-f]+|xmm\w+|st\w*|[a-d][lh])$",";",m[2],flags=re.M).strip())
    return R
if __name__=="__main__":
    A=[int(x,16) for x in sys.argv[2:]]
    if sys.argv[1]=="build": print(build())
    elif sys.argv[1]=="facts": print("\n".join(facts(A)))
    elif sys.argv[1]=="get": [print(v+"\n") for v in get(A).values()]
    else: t=time.time(); o,e=drafts(A,300); print(o); print(e[:3000]); print(round(time.time()-t,2),"s")
