#!/usr/bin/env python3
"""swarm.py N [easy|medium|mixed]: N workers side by side. Each takes one unit, gives it to a fresh DeepSeek agent (codex on Nebius) together with
the guide, the class and all drafts, marks it finished and takes the next. File ~/9mm-private/STOP ends it; ~/9mm-private/SWARM holds the wanted number."""
import subprocess,os,sys,time,threading,re,sqlite3,json,random
R=os.path.expanduser("~/9mm-private"); W=os.path.expanduser("~/Code/9mm-decomp"); LOG="/dev/shm/9mm/swarm"; os.makedirs(LOG,exist_ok=True)
NINE=os.path.expanduser("~/.local/bin/nine"); ENV={**os.environ,"CODEX_HOME":R+"/codexhome","PATH":os.path.expanduser("~/.local/bin")+":"+os.environ["PATH"]}
MODEL=os.environ.get("MODEL","deepseek/deepseek-v4.1-flash-1214"); PRE=os.environ.get("PRE","sw"); EFF=os.environ.get("EFF"); SW=R+"/SWARM"+("" if PRE=="sw" else "."+PRE)
def nine(*a,t=180):
    try: r=subprocess.run([NINE,*a],capture_output=True,text=True,timeout=t,env=ENV); return r.stdout+r.stderr
    except subprocess.TimeoutExpired: return ""
def agent(name,prompt,effort,secs):
    f=open(f"{LOG}/{name}.log","w")
    p=subprocess.Popen(["codex","exec","-m",MODEL,"-c",f"model_reasoning_effort={effort}","--dangerously-bypass-approvals-and-sandbox","--skip-git-repo-check","--ephemeral","--json","-C",W,"-"],stdin=subprocess.PIPE,stdout=f,stderr=subprocess.STDOUT,text=True,env=ENV,start_new_session=True)
    try: p.communicate(prompt,timeout=secs)
    except subprocess.TimeoutExpired:
        import signal; os.killpg(p.pid,signal.SIGKILL); p.wait()
    f.close(); s=open(f"{LOG}/{name}.log",errors="replace").read()
    if p.returncode==1 and "403 Forbidden" in s[-1500:]: refused(name)
    for l in s.splitlines():
        if '"turn.completed"' in l:
            try: u=json.loads(l)["usage"]; open(R+"/usage.tsv","a").write(f"{time.time():.0f}\t{MODEL}\t{name}\t{u['input_tokens']}\t{u.get('cached_input_tokens',0)}\t{u['output_tokens']}\n")
            except Exception: pass
    return p.returncode,s
def note(x): open(LOG+"/log","a").write(time.strftime("%H:%M:%S ",time.gmtime())+x+"\n")
def want():
    try: return int(open(SW).read())
    except Exception: return N
HOLD=[0,0]; HL=threading.Lock()
def refused(name):
    """403 from the gateway means too many requests: pause five minutes, come back with three quarters of the workers"""
    with HL:
        n=time.time()
        if n>HOLD[0]: k=max(40,want()*3//4); HOLD[0]=n+300; open(SW,"w").write(str(k)); note(f"gateway refused {name}: all wait 5 min, then {k} workers")
def barred():
    """one small request without a key: 403 = this machine is still refused"""
    r=subprocess.run(["curl","-s","-m","20","-o","/dev/null","-w","%{http_code}","https://api.otari.ai/api/v1/models"],capture_output=True,text=True); return r.stdout.strip()=="403"
def hold():
    while True:
        while time.time()<HOLD[0]: time.sleep(5+random.random()*40)
        with HL:
            if time.time()<HOLD[0]: continue
            if HOLD[0]==0 or HOLD[1]==HOLD[0]: return
            if barred(): HOLD[0]=time.time()+120; note("gateway still refuses this machine; asking again in 2 min"); continue
            HOLD[1]=HOLD[0]; note("gateway answers again"); return
def left(name):
    d=sqlite3.connect(R+"/work.db",timeout=60); r=d.execute("select f.addr from fn f join unit u on u.unit=f.unit where u.agent=? and u.state='claimed' and f.state in('open','claimed') order by f.addr",(name,)).fetchall(); d.close(); return ["%x"%a for a, in r]
def work(i):
    name=PRE+"%02d"%i; tier=TIER if TIER!="mixed" else ("medium" if i%3==2 else "easy"); wait=5; time.sleep(i*.7)
    while not os.path.exists(R+"/STOP"):
        if i>want(): time.sleep(20); continue
        c=nine("claim","--agent",name,"--tier",tier)
        if "UNIT" not in c: note(f"{name} {c.strip()[:200]}"); time.sleep(60); continue
        A=left(name); t0=time.time(); u=re.search(r"UNIT (.+?): ",c)[1]; tries=0
        while A and tries<3 and not os.path.exists(R+"/STOP"):
            hold(); tries+=1; k=re.search(r"nine class (\S+)",c); cl=nine("class",k[1]) if k and k[1]!="-" else ""; sh=nine("show",*A)
            f=re.search(r"into (\S+\.cpp)",c); old=""
            if f and os.path.exists(f[1]): old=f"\n# The file as it is now ({f[1]})\n{open(f[1]).read()[:30000]}"
            g=open(R+"/GUIDE.md").read()
            p=f"""{g}

# Your task
You are worker {name}. This unit is already claimed for you, and all you need to read is printed below, so do not run claim, class or show for it again. Write the file, run `nine check FILE`, repair, then `nine submit FILE --agent {name}`. Functions that you really cannot get right: `nine skip ADDR --agent {name} --why "exact reason"`. You are finished when every function of the unit is stored or skipped: then stop (no `nine done`, no next claim, no report). Hand in each function as soon as it passes; you are stopped after about twenty minutes. First hand in what passes, then work on identical bytes and hand in again. Do not study the tools or search the disk. `nine` is in the PATH.{' An earlier attempt left these functions open; finish them.' if tries>1 else ''}

{c}

# The class
{cl[:24000]}

# The functions
{sh[:160000]}
{old}
"""
            rc,s=agent(name,p,EFF or "high" if tier=="medium" and tries==1 else "low" if tries==1 else "medium",2400 if EFF else 1500 if tier=="medium" else 1200)
            if f and os.path.exists(f[1]) and left(name):      # finished but never handed in
                x=nine("submit",f[1],"--agent",name); k=len(A)-len(left(name)); note(f"{name} {u}: ended without handing in all; {k} of {len(A)} stored now")
            if time.time()<HOLD[0] and rc==1: tries-=1; continue
            B=left(name); bad=re.search(r"(429|rate.?limit|usage.?limit|5\d\d [A-Z][a-z]+|insufficient|quota)[^\n]{0,120}",s[-3000:],re.I) if len(B)==len(A) else None
            if len(B)==len(A) and (rc or bad): note(f"{name} {u}: no progress, exit {rc}, {bad[0] if bad else s[-200:]!r}; waiting {wait} s"); time.sleep(wait); wait=min(300,wait*2)
            else: wait=5
            A=B
        if A and not os.path.exists(R+"/STOP"): nine("skip",*A,"--agent",name,"--why","three attempts of the swarm ended without a stored version")
        nine("done","--agent",name); note(f"{name} {u}: {tries} runs, {time.time()-t0:.0f} s, {len(A)} left")
def polish(i):
    """takes finished functions that are not yet byte for byte the original, file by file, and works on a copy"""
    import shutil; name=PRE+"%02d"%i; time.sleep(i*.7); w=W+"/w/"+name; SRC=R+"/src/"
    q=lambda s,*a:(lambda d:(d.execute(s,a).fetchall(),d.commit(),d.close())[0])(sqlite3.connect(R+"/work.db",timeout=60))
    while not os.path.exists(R+"/STOP"):
        if i>want(): time.sleep(20); continue
        with HL:
            c=q("""select f.file,count(*),min(ifnull(p.n,0)) k from fn f left join polish p on p.file=f.file where f.state in('pass','partial','untested') and ifnull(f.bm,0)<1 and f.bm is not null and ifnull(p.agent,'')='' and ifnull(p.n,0)<3
              and f.file not in(select u.file from unit u where u.state='claimed' and u.file is not null) group by f.file order by k,-avg(f.bm) limit 1""")
            if c: q("insert into polish values(?,?,0,?) on conflict(file) do update set agent=excluded.agent,at=excluded.at",c[0][0],name,time.time())
        if not c: time.sleep(60); continue
        f=c[0][0]; t0=time.time(); gain="failed"
        try:
            hold(); shutil.rmtree(w,ignore_errors=True); os.makedirs(w); n=w+"/"+os.path.basename(f); old=open(SRC+f).read(); open(n,"w").write(old)
            D=dict(q("select addr,ifnull(bm,0) from fn where file=? and state in('pass','partial','untested')",f)); A=sorted((a for a in D if D[a]<1),key=lambda a:-D[a])[:10]
            sh=nine("show",*["%x"%a for a in A]); ck=nine("check",n)
            p=f"""{open(R+"/GUIDE.md").read()}

# Your task
You are worker {name}. This finished file behaves right, but some functions are not yet byte for byte the original. Edit the copy {n} until `nine check {n}` reports BYTES IDENTICAL for as many functions as possible. All you need is printed below. Do not claim, submit, skip or mark anything: your copy is taken over by itself when you end. Never make a function worse that is already identical, and never break the behaviour. Work on these first (best chance first): {" ".join("%x"%a for a in A)}. A type error in a shared header may be the reason for a difference: correct the header carefully (C++98). About twenty minutes, then you are stopped. No report at the end.

# The file ({n})
{old[:40000]}

# What nine check says now
{ck[:30000]}

# The functions
{sh[:150000]}
"""
            rc,s=agent(name,p,EFF or "medium",2400 if EFF else 1300)
            new=open(n).read()
            if new!=old and open(SRC+f).read()==old:
                r=subprocess.run(["python3",R+"/tools/m9take.py",n,f,name],capture_output=True,text=True,timeout=300,env=ENV); gain=(r.stdout+r.stderr).strip()[-200:]
            else: gain="unchanged" if new==old else "the file was changed by somebody else"
            if time.time()<HOLD[0] and rc==1: q("update polish set n=n-1 where file=?",f)
        except Exception as e: gain=repr(e)[:200]
        q("update polish set agent='',n=n+1,at=? where file=?",time.time(),f); note(f"{name} {f}: {gain} ({time.time()-t0:.0f} s)")
if __name__=="__main__":
    N=int(sys.argv[1]); TIER=sys.argv[2] if len(sys.argv)>2 else "mixed"; F=int(sys.argv[3]) if len(sys.argv)>3 else 1; MAX=max(N,120)
    if barred(): HOLD[0]=time.time()+120; note('start: gateway refuses this machine, waiting')
    if TIER=="polish":
        d=sqlite3.connect(R+"/work.db",timeout=60); d.execute("create table if not exists polish(file text primary key,agent text,n integer,at real)"); d.execute("update polish set agent=''"); d.commit(); d.close()
    T=[threading.Thread(target=polish if TIER=='polish' else work,args=(i,),daemon=True) for i in range(F,F+(MAX if F==1 else N))]; [t.start() for t in T]; [t.join() for t in T]
