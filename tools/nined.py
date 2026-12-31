#!/usr/bin/env python3
"""nined: keeps the game, the tables and the test engine in memory. Every nine command is a fork of this process,
so nothing is loaded again. Starts itself anew when the tools change."""
import os,sys,socket,json,signal,threading,random,time,traceback
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import nine as g
S=str(g.R/"tools/nine.sock")
def stamp(): return [os.stat(p).st_mtime_ns for p in(g.__file__,__file__,g.t9.__file__,g.todo.__file__,g.typed.__file__,g.m9.__file__,g.quick.__file__,g.t9.O+'/info.pkl')]
def child(c):
    m,f,_,_=socket.recv_fds(c,1<<20,3); q=json.loads(m)
    for i,x in enumerate(f): os.dup2(x,i)
    os.chdir(q["cwd"]); os.setpgid(0,0); random.seed(); sys.argv=["nine",*q["argv"]]
    sys.stdin=os.fdopen(0,"r",closefd=False); sys.stdout=os.fdopen(1,"w",buffering=1,closefd=False); sys.stderr=os.fdopen(2,"w",buffering=1,closefd=False)
    def watch():
        try: c.recv(1)
        except OSError: pass
        os.killpg(0,signal.SIGKILL)
    r=0; threading.Thread(target=watch,daemon=True).start()
    try: g.main()
    except SystemExit as e:
        r=e.code if isinstance(e.code,int) else 0 if e.code is None else 1
        if isinstance(e.code,str): print(e.code,file=sys.stderr)
    except BrokenPipeError: r=1
    except BaseException: traceback.print_exc(); r=1
    try: sys.stdout.flush(); sys.stderr.flush()
    except OSError: pass
    try: c.sendall(bytes([r&255]))
    except OSError: pass
    os._exit(r)
def main():
    t0=time.time(); st=stamp(); g.t9.info(); g.RET(); g.lib(0); g.W(); g.typed.build(); g.typed.data()
    try: g.addrs('nothing at all')
    except SystemExit: pass
    signal.signal(signal.SIGCHLD,signal.SIG_IGN)
    try: os.unlink(S)
    except OSError: pass
    s=socket.socket(socket.AF_UNIX,socket.SOCK_STREAM); s.bind(S); os.chmod(S,0o600); s.listen(128); print("ready in",round(time.time()-t0,1),"s",flush=True)
    while True:
        c,_=s.accept()
        try: new=stamp()!=st
        except OSError: new=False
        if new: c.close(); s.close(); time.sleep(.5); os.execv(sys.executable,[sys.executable,*sys.argv])
        if os.fork()==0:
            s.close(); signal.signal(signal.SIGCHLD,signal.SIG_DFL)
            try: child(c)
            finally: os._exit(1)
        c.close()
main()
