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
        dirty=git('status','--porcelain','-uno').stdout.splitlines()
        if dirty: git('commit','-qam','work in progress, before the merge')
        m=git('merge','-q','--no-edit','-m','merge of the other machine','other',ok=False)
        if m.returncode:
            # .cpp files: the incoming side wins (a file may have moved into its original source file there); m9all shows afterwards what that costs. Headers: by hand
            U=[l for l in git('status','--porcelain','-uno').stdout.splitlines() if l[:2] in('UU','AA','DU','UD','AU','UA','DD')]; u=[l[3:] for l in U]
            if not U or any(not f.endswith('.cpp') or f.startswith('include/') for f in u):
                git('merge','--abort',ok=False); raise SystemExit('CONFLICT, nothing merged: '+' '.join(u)+'\n'+(m.stdout+m.stderr)[-800:])
            for l,f in zip(U,u):
                if l[:2] in('UD','DD'): git('rm','-q','--cached','--ignore-unmatch',f); os.path.exists(SRC+'/'+f) and os.remove(SRC+'/'+f)
                else: git('checkout','--theirs','--',f); git('add','--',f)
            git('commit','-q','-m','merge of the other machine ('+', '.join(u)[:300]+': its version)'); print('taken from the other side:',*u)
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
