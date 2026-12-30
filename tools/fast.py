"""fast.py: one try in about 0.04 s. All headers are precompiled once for the compiler of the original (a memory image, so address
randomisation is off), llvm-mc assembles, m9.compare compares.
  fast.py build           the header image for the headers of now
Library: F=Fast(); F.score(text,[addr,...]) -> {addr:(identical,score,diffs)} or an error text"""
import sys,os,re,subprocess,tempfile,shutil,json,time
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,m9
O='/dev/shm/9mm/fast'; INC=m9.R+'/src/include'
OPT={'n':(),'p':('-mno-dynamic-no-pic','-fPIC'),'r':('-fno-regmove',),'e':('-fno-exceptions','-fvisibility=hidden')}
def okey(a):
    o=(*m9.options(a),*m9.pic_options(a)); return next(k for k in OPT if OPT[k]==tuple(o))
def flags(i): return ['-quiet',*m9.FL,'-nostdinc','-isystem',m9.G+'/include','-isystem',m9.R+'/stl/include','-isystem',m9.R+'/stl/include/i386-apple-darwin11','-isystem',m9.R+'/stl/cinclude','-isystem',m9.R+'/libs/boost-1.39.0/boost_1_39_0','-I'+i]
def build():
    """copies the headers, so that a later change of a header does not spoil the image; -> folder"""
    os.makedirs(O,exist_ok=True); d=tempfile.mkdtemp(dir=O,prefix='h'); i=d+'/i'; shutil.copytree(m9.tree(INC),i)
    open(d+'/h.h','w').write(m9.PRE+'#include "all.h"\n#include "functions.h"\n#include "globals.h"\n')
    A=flags(i); P=[]
    for k in OPT: # one image per set of switches
        os.mkdir(d+'/'+k); shutil.copy(d+'/h.h',d+'/'+k+'/h.h')
        P.append(subprocess.Popen(['setarch','i686','-R',m9.G+'/cc1plus',*A,*OPT[k],d+'/'+k+'/h.h','--output-pch='+d+'/'+k+'/h.h.gch','-o',d+'/x'+k],stderr=subprocess.PIPE,text=True))
    for p,k in zip(P,OPT):
        e=p.communicate()[1]
        if p.returncode or not os.path.exists(d+'/'+k+'/h.h.gch'): shutil.rmtree(d); raise SystemExit('header image failed: '+e[:1500])
    json.dump(A,open(d+'/args','w')); os.symlink(d,O+f'/new{os.getpid()}'); os.rename(O+f'/new{os.getpid()}',O+'/now')
    L=sorted((x for x in os.listdir(O) if x.startswith('h')),key=lambda x:os.stat(O+'/'+x).st_mtime)
    for x in L[:-3]: shutil.rmtree(O+'/'+x,ignore_errors=True)
    return d
def RG(x): return re.sub(r'\b(e?[abcd]x|[abcd]l|e?[sd]i)\b','R',re.sub(r'^\S+ ','',x))
class Fast:
    def __init__(s):
        s.d=os.path.realpath(O+'/now'); s.A=json.load(open(s.d+'/args')); s.w=tempfile.mkdtemp(dir='/dev/shm/9mm/t'); s.n=0; s.I=t9.info(); s.c={}
    def close(s): shutil.rmtree(s.w,ignore_errors=True)
    def asm(s,text,k='n',start=0):
        s.n+=1; p=s.w+'/x'; open(p+'.cpp','w').write(m9.conv(text))
        try: r=subprocess.run(['setarch','i686','-R',m9.G+'/cc1plus',*s.A,*OPT[k],'-include',s.d+'/'+k+'/h.h',p+'.cpp','-o',p+'.s'],capture_output=True,text=True,timeout=20,env={'PATH':'/usr/bin:/bin','PEEP_START':str(start)})
        except subprocess.TimeoutExpired: return 'took too long',None
        if r.returncode: return '\n'.join(re.sub(r'^\S*x\.cpp:','',l) for l in r.stderr.splitlines() if 'error' in l or 'sorry' in l)[:1500] or r.stderr[-300:],None
        x=open(p+'.s').read(); x=re.sub(r'\.section __TEXT,__textcoal_nt[^\n]*','.text',re.sub(r'\bcmov([lw])\.(\w+)',r'cmov\2\1',x)); return None,x
    def score(s,text,A):
        """tries the other start states of the scratch register search where only registers differ"""
        o=s.score1(text,A)
        if isinstance(o,str): return o
        for st in m9.STARTS[1:]:
            L=[a for a,r in o.items() if not r[0] and not isinstance(r[2],str) and (any(len(x)==len(y) and [RG(v) for v in x]==[RG(v) for v in y] for _,x,y in r[2]) or sorted(m9.loose(RG(v)) for d in r[2] for v in d[1])==sorted(m9.loose(RG(v)) for d in r[2] for v in d[2]))]
            if not L: break
            for a,r in s.score1(text,L,st).items():
                if r[:2]>o[a][:2]: o=dict(o); o[a]=r
        return o
    def file(s,text,want):
        """a whole file -> {address: result} for the functions of `want` that it defines, or an error text"""
        e,x=s.asm(text,okey(want[len(want)//2]))
        if e: return e
        have=set(re.findall(r'^"?([^\s":]+)"?:',x,re.M)); A=[a for a in want if any(n in have for n in s.I['F'][a])]
        return s.score(text,A) if A else {}
    def score1(s,text,A,start=0):
        e,x=s.asm(text,okey(A[len(A)//2]),start)
        if e: return e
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
