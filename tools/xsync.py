"""xsync.py out REF | in: moves finished functions between the two machines. out: git bundle since REF + rows of work.db as one tar on stdout. in: reads it, merges, takes over rows (bm=null until m9all has compared here)."""
import sys,os,glob,shutil,subprocess as sp,sqlite3,json,tarfile,io,time,tempfile
R=os.path.expanduser('~/9mm-private'); SRC=R+'/src'
def git(*a,ok=True):
    r=sp.run(['git','-C',SRC,'-c','user.name=decomp','-c','user.email=decomp@localhost',*a],capture_output=True,text=True)
    if ok and r.returncode: raise SystemExit('git '+' '.join(a)+': '+(r.stdout+r.stderr)[-1500:])
    return r
C='addr,state,agent,file,ret,cov,why,at,bm'
if sys.argv[1]=='out':
    ref=sys.argv[2]; d=tempfile.mkdtemp(); n=git('rev-list','--count',ref+'..master').stdout.strip()
    if n!='0': git('bundle','create',d+'/b',ref+'..master')
    db=sqlite3.connect(R+'/work.db',timeout=60); json.dump([list(r) for r in db.execute(f"select {C} from fn where file is not null and state in('pass','partial','untested')")],open(d+'/r','w'))
    for q in glob.glob(R+'/notes/*_same.json'): shutil.copy(q,d)      # lists of whole-file tools
    t=tarfile.open(fileobj=sys.stdout.buffer,mode='w|gz'); [t.add(d+'/'+x,x) for x in sorted(os.listdir(d))]; t.close(); print(n,'commits',file=sys.stderr)
else:
    d=tempfile.mkdtemp(); tarfile.open(fileobj=sys.stdin.buffer,mode='r|gz').extractall(d,filter='data')
    if os.path.exists(d+'/b'):
        git('fetch','-q',d+'/b','+master:refs/heads/other')
        import fcntl; sy=open(R+'/tools/sync.lock','w'); fcntl.flock(sy,fcntl.LOCK_EX) # the swarm stores nothing meanwhile
        dirty=git('status','--porcelain','-uno').stdout.splitlines()
        if dirty: git('commit','-qam','work in progress, before the merge')
        m=git('merge','--no-commit','--no-ff','other',ok=False); note=[]
        if m.returncode and 'CONFLICT' not in m.stdout+m.stderr: raise SystemExit('merge refused: '+(m.stdout+m.stderr)[-600:])
        if m.returncode:
            # headers: conflicting places only, from the side that owns the class (notes/theirs: folders of include/ that the other machine owns).
            # .cpp files: the incoming side (a file may have moved into its original source file there). m9all shows afterwards what that costs.
            try: O=tuple('include/'+x for x in open(R+'/notes/theirs').read().split())
            except OSError: O=()
            for l in git('status','--porcelain','-uno').stdout.splitlines():
                k,f=l[:2],l[3:]
                if k not in('UU','AA','DU','UD','AU','UA','DD'): continue
                head=f.startswith('include/'); th=f.startswith(O) if head else True; note.append(f+(' <' if th else ' ='))
                if head and k in('UU','AA'):
                    t=tempfile.mkdtemp()
                    for n in(1,2,3): open(f'{t}/{n}','wb').write(sp.run(['git','-C',SRC,'show',f':{n}:{f}'],capture_output=True).stdout)
                    x=sp.run(['git','merge-file','-p','--theirs' if th else '--ours',t+'/2',t+'/1',t+'/3'],capture_output=True).stdout; open(SRC+'/'+f,'wb').write(x); git('add','--',f)
                elif k in('UD','DD') and th or k=='DU' and not th: git('rm','-q','--cached','--ignore-unmatch','--',f); os.path.exists(SRC+'/'+f) and os.remove(SRC+'/'+f)
                elif k=='UD': git('add','--',f)
                else: git('checkout','--theirs','--',f); git('add','--',f)
        sys.path.insert(0,R+'/tools'); import m9
        q=d+'/all.cpp'; open(q,'w').write('#include "all.h"\n#include "functions.h"\n#include "globals.h"\n')
        try: shutil.rmtree(m9.compile_(q,SRC+'/include'),ignore_errors=True)
        except m9.GccError as e: git('merge','--abort',ok=False); raise SystemExit('the merged headers do not compile, nothing merged ('+', '.join(note)+'):\n'+str(e)[:1500])
        r=git('commit','-q','-m','merge of the other machine'+(' ('+', '.join(note)[:600]+')' if note else ''),ok=False); print('merged;',len(note),'conflicts settled:',*note[:40])
    try: sy.close()
    except NameError: pass
    db=sqlite3.connect(R+'/work.db',timeout=60); H={a:(b,f) for a,b,f in db.execute('select addr,bm,file from fn')}; n=0
    for r in json.load(open(d+'/r')):
        b,f=H.get(r[0],(None,None))
        gone=bool(f) and not os.path.exists(SRC+'/'+f)
        if not gone and (b==1 or f==r[3]) or not os.path.exists(SRC+'/'+r[3]) or (f and not gone and (r[8] or 0)<=(b or 0)): continue
        db.execute('update fn set state=?,agent=?,file=?,ret=?,cov=?,why=?,at=?,bm=0 where addr=?',(*r[1:8],r[0])); n+=1
    # notes/own: names of the lists that this machine makes itself ('not a b': all but these); only the others are taken over
    try: w=open(R+'/notes/own').read().split()
    except OSError: w=[]
    mine=lambda x:x not in w[1:] if w[:1]==['not'] else x in w
    for q in glob.glob(d+'/*_same.json'):
        x=os.path.basename(q)[:-10]
        if not mine(x): shutil.copy(q,R+'/notes/'); print('list',x,len(json.load(open(q))))
    db.commit(); print('taken over:',n,'functions, to be compared here; head',git('rev-parse','--short','master').stdout.strip())
