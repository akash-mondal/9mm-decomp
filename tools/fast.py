"""fast.py: one try in about 0.04 s. All headers are precompiled once for the compiler of the original (a memory image, so address
randomisation is off), llvm-mc assembles, m9.compare compares.
  fast.py build           the header image for the headers of now
Library: F=Fast(); F.score(text,[addr,...]) -> {addr:(identical,score,diffs)} or an error text"""
import sys,os,re,subprocess,tempfile,shutil,json,time
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9
CCB=os.path.expanduser('~/9mm-private/gcc42/f/b/gcc'); ENV={}; O='/dev/shm/9mm/fast'; INC=m9.R+'/src/include'
OPT={'n':(),'p':('-mno-dynamic-no-pic','-fPIC'),'r':('-fno-regmove',),'e':('-fno-exceptions','-fvisibility=hidden')}
def okey(a):
    o=(*m9.options(a),*m9.pic_options(a)); return next(k for k in OPT if OPT[k]==tuple(o))
def flags(i): return ['-quiet',*m9.FL,'-nostdinc','-isystem',m9.G+'/include','-isystem',m9.R+'/stl/include','-isystem',m9.R+'/stl/include/i386-apple-darwin11','-isystem',m9.R+'/stl/cinclude','-isystem',m9.R+'/libs/boost-1.39.0/boost_1_39_0','-I'+i]
def build():
    """copies the headers, so that a later change of a header does not spoil the image; -> folder.
    Two sets of images: HEADER_INLINE marks its functions as used, so that whole files write them out; for one try that means writing out and optimising about
    2,000 functions (1.5 s instead of 0.25). So the first set has plain inline there; F/ is the full set, for functions that are inline in the header themselves"""
    os.makedirs(O,exist_ok=True); d=tempfile.mkdtemp(dir=O,prefix='h'); P=[]
    for D in (d,d+'/F'):
        i=D+'/i'; shutil.copytree(m9.tree(INC),i)
        if D==d:
            for r,_,L in os.walk(i):
                for f in L:
                    if f=='std.h' and r==i: continue
                    p=r+'/'+f; t=open(p,errors='surrogateescape').read(); u=re.sub(r'\bHEADER_INLINE\b','inline',t)
                    if u!=t: open(p+'.n','w',errors='surrogateescape').write(u); os.replace(p+'.n',p)
        A=flags(i)
        for k in OPT: # one image per set of switches
            os.mkdir(D+'/'+k); open(D+'/'+k+'/h.h','w').write(m9.PRE+'#include "all.h"\n#include "functions.h"\n#include "globals.h"\n')
            P.append((D,k,subprocess.Popen(['setarch','i686','-R',CCB+'/cc1plus',*A,*OPT[k],D+'/'+k+'/h.h','--output-pch='+D+'/'+k+'/h.h.gch','-o',D+'/x'+k],stderr=subprocess.PIPE,text=True)))
            if D==d: # without the declarations of all functions and variables, for texts that start with //own: they bring the includes of their file, whose own declarations may differ
                os.mkdir(D+'/'+k+'0'); open(D+'/'+k+'0/h.h','w').write(m9.PRE+'#include "all.h"\n')
                P.append((D,k+'0',subprocess.Popen(['setarch','i686','-R',CCB+'/cc1plus',*A,*OPT[k],D+'/'+k+'0/h.h','--output-pch='+D+'/'+k+'0/h.h.gch','-o',D+'/x'+k+'0'],stderr=subprocess.PIPE,text=True)))
        json.dump(A,open(D+'/args','w'))
    for D,k,p in P:
        e=p.communicate()[1]
        if p.returncode or not os.path.exists(D+'/'+k+'/h.h.gch'): shutil.rmtree(d); raise SystemExit('header image failed: '+e[:1500])
    os.symlink(d,O+f'/new{os.getpid()}'); os.rename(O+f'/new{os.getpid()}',O+'/now')
    L=sorted((x for x in os.listdir(O) if x.startswith('h')),key=lambda x:os.stat(O+'/'+x).st_mtime)
    for x in L[:-2]: shutil.rmtree(O+'/'+x,ignore_errors=True)
    return d
def RG(x): return re.sub(r'\b(e?[abcd]x|[abcd]l|e?[sd]i)\b','R',re.sub(r'^\S+ ','',x))
class Fast:
    def __init__(s):
        s.d=os.path.realpath(O+'/now'); s.A=json.load(open(s.d+'/args')); s.AF=json.load(open(s.d+'/F/args')) if os.path.exists(s.d+'/F/args') else None; s.fu=set(); s.st={}; s.sv={}; s.w=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); s.n=0; s.I=t9.info(); s.c={}
    def server(s,k,full,pre=True):
        """a compiler that has the headers loaded and copies itself for every try"""
        q=s.sv.get((k,full,pre))
        if q and q.poll() is None: return q
        d=s.w+f'/{k}{int(full)}{int(pre)}'; os.makedirs(d,exist_ok=True); open(d+'/m.cpp','w').write('#include "x.cpp"\n')
        q=subprocess.Popen(['setarch','i686','-R',CCB+'/cc1plus',*(s.AF if full else s.A),*OPT[k[0]],'-include',s.d+('/F/' if full else '/')+k+'/h.h','m.cpp','-o','m.s'],cwd=d,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,env={'PATH':'/usr/bin:/bin','PCHSERVE':'1',**({} if pre else {'NOPRE':'1'})})
        if q.stdout.readline().strip()!='ready': raise RuntimeError('the compiler server does not start')
        s.sv[(k,full,pre)]=q; return q
    def close(s):
        for q in s.sv.values(): q.stdin.close()
        s.sv={}; shutil.rmtree(s.w,ignore_errors=True)
    def asm(s,text,k='n',start=0,full=False,pre=True):
        s.n+=1; p=s.w+'/x'; open(p+'.cpp','w').write(m9.conv(text))
        if text[:5]=='//own' and not full and os.path.exists(s.d+f'/{k}0/h.h.gch'): k+='0'
        q=s.server(k,full,pre)
        try: q.stdin.write(' '.join([s.w,str(start),*(f'{a}={b}' for a,b in ENV.items())])+'\n'); q.stdin.flush(); rc=q.stdout.readline().strip()
        except BaseException: q.kill(); s.sv.pop((k,full,pre),None); raise # an alarm of the caller: the answer would come too late and belong to the next question
        if rc!='0':
            if rc in('','200'): return 'took too long',None
            e=open(p+'.err',errors='replace').read()
            if pre and 'specialization of' in e: return s.asm(text,k[0],start,full,False) # the headers' templates are made in advance; a text with its own version of one needs a server without that
            return '\n'.join(re.sub(r'^\S*x\.cpp:','',l) for l in e.splitlines() if 'error' in l or 'sorry' in l)[:1500] or e[-300:],None
        x=open(p+'.s').read(); x=re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',x)); return None,x
    def score(s,text,A,quick=None):
        """tries the other start states of the scratch register search where only registers differ"""
        if quick is not None: # the start state is known from the text this one was made from: one run instead of up to 11
            o=s.score1(text,A,quick)
            return o
        o=s.score1(text,A)
        for a in A: s.st[a]=0
        if isinstance(o,str): return o
        for st in m9.STARTS[1:]:
            L=[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and (any(len(x)==len(y) and [RG(v) for v in x]==[RG(v) for v in y] for _,x,y in r[2]) or sorted(m9.loose(RG(v)) for d in r[2] for v in d[1])==sorted(m9.loose(RG(v)) for d in r[2] for v in d[2]))]
            if not L: break
            for a,r in s.score1(text,L,st).items():
                if r[:2]>o[a][:2]: o=dict(o); o[a]=r; s.st[a]=st
        return o
    def file(s,text,want):
        """a whole file -> {address: result} for the functions of `want` that it defines, or an error text"""
        e,x=s.asm(text,okey(want[len(want)//2]),full=s.AF is not None)
        if e: return e
        have=set(re.findall(r'^"?([^\s":]+)"?:',x,re.M)); A=[a for a in want if any(n in have for n in s.I['F'][a])]
        return s.score(text,A) if A else {}
    def score1(s,text,A,start=0):
        fu=s.AF is not None and not s.fu.isdisjoint(A); e,x=s.asm(text,okey(A[len(A)//2]),start,fu)
        if e: return e
        if s.AF is not None and not fu:
            L=[a for a in A if not any('\n'+n+':' in x or '\n"'+n+'":' in x for n in s.I['F'][a])]
            if L:
                e,y=s.asm(text,okey(A[len(A)//2]),start,True)
                if not e:
                    x=y; s.fu.update(a for a in L if any('\n'+n+':' in x or '\n"'+n+'":' in x for n in s.I['F'][a]))
        k=hash(re.sub(r'(?m)^\s*\.file.*$','',x)),tuple(A)
        if k in s.c: return s.c[k]
        p=s.w+'/x'; open(p+'.s','w').write(t9.as_apple(x))
        r=subprocess.run(['llvm-mc-18','-triple=i386-apple-macosx10.7','-filetype=obj',p+'.s','-o',p+'.o'],capture_output=True,text=True,timeout=60)
        if r.returncode: return 'assembler: '+r.stderr[:300]
        o={}
        for a in A:
            w=''
            for n in s.I['F'][a]:
                try: o[a]=m9.compare(a,s.I['NEXT'][a]-a,t9.link(p+'.o',n)); break
                except Exception as e: w=str(e)[:300]
            else: o[a]=(False,0.0,w)
        s.c[k]=o
        if len(s.c)>4000: s.c.clear()
        return o
if __name__=='__main__': t=time.time(); print(build(),round(time.time()-t,1),'s')
