"""perm.py SECONDS: random rewriting of near misses, no model involved.
Takes functions whose C++ compiles to nearly the original bytes, rewrites small parts without changing the meaning (order of statements, temporaries,
form of loops and conditions, ...), compiles with the compiler of the original, keeps what comes closer. What becomes identical is simplified again and
handed to auto.py (table held), which puts it into its file.
The rewriting rules are mutate.py, taken from the Byte Tactics project (MIT, see there)."""
import sys,os,re,time,random,pickle,collections,json
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9,fast,gen,mutate as M,nine as g
sys.path.append(os.path.dirname(os.path.abspath(__file__))+"/night"); import aim
def AIMED(): return os.environ.get("AIM","0")=="1" # only rewrite lines whose machine code is wrong
P='/dev/shm/9mm/perm.pkl'; FI=None; F=None
W=dict(include=0,convention=0,self_store=0,drop_self_store=0,goto_polarity=0,goto_back=0,loop_back=0,extract_helper=0,extract_stmts=0,inline_helper=0,dead_helper=0,dead_decl=0,strip_braces=0,do_while0=0,cast=5,temp_intro=16,temp_inline=14,swap_commutative=12,flip_compare=9,negate_if=10,zero_compare=6)
def info():
    fi=M.FileInfo(); 
    for r,_,L in os.walk(fast.INC):
        for f in L:
            if not f.endswith('.h'): continue
            t=open(r+'/'+f,errors='replace').read().encode('utf8').decode('latin-1'); t=re.sub(r'\b(HEADER_INLINE|FORCE_INLINE)\b',lambda m:' '*len(m[0]),t)
            try: x=M.build_file_info(M.parse(t).root_node,t)
            except Exception: continue
            for k in('structs','globals','funcs','func_params'):
                for a,b in getattr(x,k).items(): getattr(fi,k).setdefault(a,b)
            for k in('consts','macros','union_fields','types'): getattr(fi,k).update(getattr(x,k))
    return fi
def rate(r): return 2.0 if r[0] else r[1]-.004*min(len(r[2]),20) if not isinstance(r[2],str) else -1
def own(t,rng):
    """rewrites that the library does not know"""
    k=rng.randrange(7)
    if k==0: L=[m for m in re.finditer(r'\n    , (\w+)\(([^\n]*)\)(?=\n)',t)]; m=rng.choice(L) if L else None; return t[:m.start()]+t[m.end():].replace('\n{\n',f'\n{{\n    {m[1]} = {m[2] or 0};\n',1) if m else t
    if k==1:
        L=[m for m in re.finditer(r'\bif \(([\w.\->\[\]]+)\)',t)]; m=rng.choice(L) if L else None; return t[:m.start()]+f'if ({m[1]} != 0)'+t[m.end():] if m else t
    if k==2:
        L=[m for m in re.finditer(r'\b(int|unsigned int|bool|unsigned char|char|short|unsigned short) (\w+)(?= =|;)',t)]; m=rng.choice(L) if L else None
        return t[:m.start()]+rng.choice(['int','unsigned int','bool','unsigned char','char','short','const int'])+' '+m[2]+t[m.end():] if m else t
    if k==3:
        L=[m for m in re.finditer(r'\n( +)if \((.+)\) \{\n((?:\1 +.*\n)+)\1\}\n\1return ([^;]+);',t)]; m=rng.choice(L) if L else None
        if not m or not re.search(r'return [^;]+;\n$',m[3]): return t
        r=re.search(r'return ([^;]+);\n$',m[3]); return t[:m.start()]+f'\n{m[1]}if (!({m[2]})) {{\n{m[1]}    return {m[4]};\n{m[1]}}}\n'+re.sub(r'(?m)^    ','',m[3]).rstrip()+t[m.end():]
    if k==4:
        L=[m for m in re.finditer(r'\n( +)([\w:<>]+ \*?)(\w+) = ([^;\n]+);\n\1return \3;',t)]; m=rng.choice(L) if L else None; return t[:m.start()]+f'\n{m[1]}return {m[4]};'+t[m.end():] if m else t
    if k==5:
        L=[m for m in re.finditer(r'\n( +)if \((.+)\) \{\n\1    return ([^;]+);\n\1\}\n\1return ([^;]+);',t)]; m=rng.choice(L) if L else None; return t[:m.start()]+f'\n{m[1]}return {m[2]} ? {m[3]} : {m[4]};'+t[m.end():] if m else t
    L=[m for m in re.finditer(r'\breturn ([^;?]+) \? ([^;:?]+) : ([^;?]+);',t)]; m=rng.choice(L) if L else None; return t[:m.start()]+f'if ({m[1]}) {{\n        return {m[2]};\n    }}\n    return {m[3]};'+t[m.end():] if m else t
class Late(Exception): pass
def rang(*_): raise Late()
def climb(x):
    """some rewrites never end on some texts: an alarm that rings again and again ends them, the best version so far counts"""
    import signal
    signal.signal(signal.SIGALRM,rang); signal.setitimer(signal.ITIMER_REAL,x[3]+20,4)
    try: return climb_(x)
    except Late: return x[0],x[1],-1,1,'too slow'
    finally: signal.setitimer(signal.ITIMER_REAL,0)
def climb_(x):
    a,t,sc,secs,tries=x; global F
    if F is None or F.d!=os.path.realpath(fast.O+'/now'):
        if F: F.close()
        F=fast.Fast()
    rng=random.Random(hash((a,tries,time.time()))); A=[a]; end=time.time()+secs; tag=f'// FUNCTION: GAMEMD 0x{a:x}\n'; spec=M.TargetSpec(a); n=0
    try:
        i=t.rfind('\n',0,max(0,t.find('\n{')))+1; head,body=t[:i],t[i:]
        mu=M.Mutator(tag+t if not head else head+tag+body,spec,W); mu.fi=FI
        r=F.score(t,A)
        if isinstance(r,str): return a,t,-1,1,False
        first=r[a][1]; best=(rate(r[a]),t); cur=best; seen={t}; ups=[first,t]
        fo={}
        if AIMED() and first<1:
            q=aim.focus(F,t,a)
            if q: fo={None:q,t:q}
        while time.time()<end and best[0]<2:
            base=cur[1]; 
            if rng.random()<.25: u=own(base,rng)
            else:
                i=base.rfind('\n',0,max(0,base.find('\n{')))+1; u,_=mu.mutate(base[:i]+tag+base[i:],rng,rng.choice((1,1,1,2,2,3))); u=u.replace(tag,'')
            if fo and u!=base and AIMED() and not aim.touches(base,u,fo.get(base) or fo[None],0) and rng.random()<.85:
                n+=.0005
                if time.time()>end: break
                continue
            if u in seen: 
                if time.time()>end: break
                n+=.02
                if n>4000: break
                continue
            seen.add(u); n+=1; r=F.score(u,A,F.st.get(a,0) if rng.random()<.93 else None)
            if isinstance(r,str): continue
            v=rate(r[a])
            if v>=cur[0]-(.02 if rng.random()<.06 else 0): cur=(v,u)
            if v>best[0]:
                best=(v,u)
                if fo and v<2:
                    q=aim.focus(F,u,a)
                    if q: fo[None]=fo[u]=q
                if r[a][1]>ups[0]: ups=[r[a][1],u]
            elif rng.random()<.02: cur=best
        if best[0]==2: # the simplest text that is still identical
            mu.weights={k:M.SIMPLIFY.get(k,0) for k in M.MUTATIONS}; mu.simplify=True; t1=best[1]; e2=time.time()+min(6,secs)
            while time.time()<e2:
                i=t1.rfind('\n',0,max(0,t1.find('\n{')))+1; u,_=mu.mutate(t1[:i]+tag+t1[i:],rng,1); u=u.replace(tag,'')
                if u==t1 or len(u)>=len(t1): continue
                r=F.score(u,A)
                if not isinstance(r,str) and r[a][0]: t1=u
            return a,t1,2,n,True
        if ups[0]>first+.003:
            with open('/dev/shm/9mm/perm_up.jsonl','a') as q: q.write(json.dumps(dict(a=a,first=first,best=ups[0],text=ups[1],at=time.time()))+'\n')
        return a,best[1],best[0],n,False
    except Late:
        import signal; signal.setitimer(signal.ITIMER_REAL,0)
        try:
            if best[0]==2: return a,best[1],2,n,True
            return a,best[1],best[0],n,'too slow'
        except NameError: return a,t,-1,1,'too slow'
    except Exception as z: return a,t,sc if sc is not None else -1,1,'bug '+repr(z)[:120]
def old(x):
    """old_ with a memory: the texts of a file stay the same until the file or the headers change"""
    import zlib; f,A=x; D='/dev/shm/9mm/night/old'; os.makedirs(D,exist_ok=True)
    try: k=D+'/c%08x.pkl'%zlib.crc32((f+os.path.realpath(fast.O+'/now')).encode()+open(g.SRC/f,'rb').read())
    except OSError: return []
    try: done,o=pickle.load(open(k,'rb'))
    except Exception: done,o=set(),{}
    new=[a for a in A if a not in done]
    if new:
        r=old_((f,new))
        if r is None: return [(a,o[a]) for a in A if a in o] # out of time: ask again next time
        o.update(r); done|=set(new); q=k+'.%d'%os.getpid(); pickle.dump((done,o),open(q,'wb')); os.replace(q,k)
    return [(a,o[a]) for a in A if a in o]
def rest(F,t,inc,A):
    """what the order of the names does not tell (several classes with the same function name, templates, conflicts with the headers): every definition with that name is compiled and shows itself what it is.
    -> texts with //own at the start; the definition stands between //<< and //>>, exactly as in the file"""
    import link; o={}; I=t9.info(); own='//own\n'+'\n'.join(inc)+'\n'; D=link.defs(own+t)
    base=lambda s:re.sub(r'\s|<.*','',s).split('::')[-1]
    def dem(a):
        n=g.dem(a)
        for _ in range(4): n=re.sub(r'<[^<>]*>','',n)
        n=n.replace('operator()','operator@').replace('(anonymous namespace)',''); n=re.sub(r'\(.*','',n); return re.sub(r'.*[\s:]','',n) if 'operator' not in n else 'operator'+n.split('operator')[-1].strip()
    inst=[p for p in D if p[0]=='decl' and re.match(r'(?:\s*namespace [\w:]*\s*\{\n)*\s*template\s+(?!<)',p[1])]
    for a in A:
        w=dem(a)
        for i,p in enumerate(D):
            if p[0] not in('fn','decl') or '{' not in p[1] or p in inst: continue
            q=re.match(r'((?:namespace[^\n{]*\{\n|extern "C" \{\n)*)(.*?)((?:\n\})*)$',p[1],re.S)
            if not q: continue
            pre,b,post=q.groups(); n=pre.count('{\n')
            post='\n}'*n; b=p[1][len(pre):len(p[1])-len(post)] if n else p[1][len(pre):]
            if t.count(b)!=1 or not re.search(r'(?:\b|~|::)'+re.escape(w)+r'\s*\(',b.split('{')[0]) : continue
            decs=[x[1] for j,x in enumerate(D) if x[0]=='decl' and j!=i and x not in inst]
            tail='\n'.join(x[1] for x in inst)
            for _ in range(8):
                u=own+'\n'.join(decs)+'\n\n'+pre+'//<<\n'+b+'\n//>>'+post+'\n'+tail+'\n'; e,x=F.asm(u,fast.okey(a))
                if not e: break
                m=re.search(r"redefinition of '(?:const )?(?:struct |class |union |enum )?([^']+)'",e); k=len(decs)
                if m:
                    nm=re.sub(r'\(.*|<.*','',m[1]).split('::')[-1].split()[-1]; decs=[y for y in decs if not re.search(r'\b(?:struct|class|union|enum)\s+'+re.escape(nm)+r'\b[^;(]*\{',y)]
                    if len(decs)<k: continue
                m=re.search(r"'(?:\w+::)*(\w+)' (?:was not declared|is not a member)",e)
                if m:
                    y=[z for z in D if z[0]=='fn' and '::' not in z[2] and base(z[2])==m[1]]; y=[re.sub(r'\s*\{\s*$','',re.split(r'\n?\{(?!\n(?:namespace|extern))',re.sub(r'^((?:namespace[^\n{]*\{\n|extern "C" \{\n)*)','',z[1]),1)[0]) and (re.match(r'((?:namespace[^\n{]*\{\n|extern "C" \{\n)*)',z[1])[1],re.split(r'\{',re.sub(r'^((?:namespace[^\n{]*\{\n|extern "C" \{\n)*)','',z[1]),1)[0]) for z in y]
                    y=[h+s.rstrip()+';'+'}'*h.count('{') for h,s in y]
                    if y and y[0] not in decs: decs.insert(0,y[0]); continue
                break
            if e: continue
            if any('\n'+n+':' in x or '\n"'+n+'":' in x for n in I['F'][a]): o[a]=u; break
    return o
def old_(x):
    """near misses in the files: the definitions with the declarations that the file makes for itself"""
    import link; f,A=x; global F
    if F is None: F=fast.Fast()
    import signal
    def late(*_): raise TimeoutError
    signal.signal(signal.SIGALRM,late); signal.alarm(300)
    try:
        t=open(g.SRC/f).read(); o={}
        def take(t,A,own=''):
            m,e=link.order(F,own+t,A)
            if e: return
            D=link.defs(own+t); dec='\n'.join(p[1] for p in D if p[0]=='decl')
            for i,p in enumerate(D):
                if p[0]=='fn' and m.get(i) in A and m[i] not in o:
                    u=own+(dec+'\n\n' if dec else '')+p[1]+'\n'
                    if not F.asm(u,fast.okey(m[i]))[0]: o[m[i]]=u
        inc=list(dict.fromkeys(re.findall(r'(?m)^[ \t]*#[ \t]*include[^\n]*',t))); sy='\n'.join(l for l in inc if '<' in l)+'\n'
        for own in ('',sy,'//own\n'+'\n'.join(inc)+'\n','//own\n'+'\n'.join(l for l in inc if '<' not in l)+'\n'): # its declarations may not go with those of the headers for all
            B=[a for a in A if a not in o]
            if B: take(t,B,own)
        B=[a for a in A if a not in o]
        if B: o.update(rest(F,t,inc,B))
        return list(o.items())
    except TimeoutError: return None
    except BaseException: return []
    finally: signal.alarm(0)
def main(T=240):
    global FI
    t0=time.time(); d=g.W(); I=t9.info(); FI=info(); S=pickle.load(open(P,'rb')) if os.path.exists(P) else {} # address -> [score, text, tries]
    R={r[0]:(r[1] or 0,r[2],r[3]) for r in d.execute('select addr,bm,file,state from fn')}
    try: X=pickle.load(open('/dev/shm/9mm/auto.pkl','rb'))
    except OSError: X={}
    for a,(b,w,_) in X.items():
        if b and .55<=b[1]<1 and (a not in S or S[a][0]<b[1]-.05): S[a]=[b[1]-.05,b[3],S.get(a,[0,'',0])[2]]
    Q=collections.defaultdict(list)
    for a,(bm,f,st) in R.items():
        if f and .5<=bm<1 and (a not in S or S[a][0]<bm-.05): Q[f].append(a)
    with Pool(int(os.environ.get("N","6"))) as p:
        for L in p.imap_unordered(old,Q.items()):
            for a,t in L: S[a]=[R[a][0]-.05,t,S.get(a,[0,'',0])[2]]
        L=[a for a in S if a in R and R[a][0]<1 and R[a][2]!='claimed' and S[a][0]>.4]; z=lambda a:I['NEXT'][a]-a
        L.sort(key=lambda a:S[a][2]/60+(1-S[a][0])*12+z(a)/120); secs=int(os.environ.get('SECS','12')); left=T if 'SECS' in os.environ else T-(time.time()-t0); pickle.dump(S,open(P+'.tmp','wb')); os.rename(P+'.tmp',P); L=L[:int(max(1,left/secs)*(int(os.environ['N']) if 'SECS' in os.environ else 15))]
        print(time.strftime('%H:%M:%S',time.gmtime()),len(S),'near misses,',len(L),'now;',round(time.time()-t0),'s to prepare'); sys.stdout.flush(); won=[]; n=0; up=0; bug=collections.Counter()
        for a,t,sc,k,ok in p.imap_unordered(climb,[(a,S[a][1],S[a][0],secs,S[a][2]) for a in L]):
            n+=k; up+=sc>S[a][0]+.051; S[a]=[sc if sc>=0 else S[a][0]-.3,t,S[a][2]+k]
            if isinstance(ok,str): bug[ok[:80]]+=1
            if ok is True: won.append(a); d.execute('insert or replace into held values(?,?,?,?)',(a,t,None,time.time())); d.commit(); S.pop(a)
    pickle.dump(S,open(P+'.tmp','wb')); os.rename(P+'.tmp',P); print(f'{len(won)} IDENTICAL of {len(L)}, {up} came closer, {n:.0f} variants, {time.time()-t0:.0f} s; {sum(map(z,won))} bytes',dict(bug.most_common(3))); [print(hex(a),g.dem(a)[:80]) for a in won[:12]]
if __name__=='__main__': main(*map(int,sys.argv[1:]))
