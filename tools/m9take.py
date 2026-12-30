"""m9take.py COPY FILE AGENT: puts a reworked copy in the place of a stored file, if no function got worse and more bytes are the original's"""
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import nine as g,time
c,f,ag=sys.argv[1:]; d=g.W(); t=open(c).read(); e=g.style(t)
if e: raise SystemExit('refused, style: '+e[0])
S={r['addr']:r for r in d.execute("select * from fn where file=? and state in('pass','partial','untested')",(f,))}
M=g.bytes_(c,list(S)); q=lambda a:1.0 if M[a][0] else min(M[a][1],.999)
lost=[a for a in S if (S[a]['bm'] or 0)==1 and not M[a][0]]
if lost: raise SystemExit(f'refused: {len(lost)} functions no longer identical')
gain=[a for a in S if q(a)>(S[a]['bm'] or 0)+1e-6]
if not gain: raise SystemExit('no gain')
need={a for a in S if not M[a][0] and S[a]['state']!='untested'}
if need:
    ok={a for a,r,rt in g.run(c,need) if r['verdict'] in('PASS','NOINPUT')}
    if need-ok: raise SystemExit(f'refused: {len(need-ok)} functions behave differently now')
p=g.SRC/f; tmp=str(p)+'.tmp'; open(tmp,'w').write(t); os.rename(tmp,p)
for a in S: d.execute("update fn set bm=?,state=case when ? then 'pass' else state end where addr=?",(q(a),M[a][0],a))
new=sum(M[a][0] and (S[a]['bm'] or 0)<1 for a in S); g.ev(d,ag,'bytes',None,f'{f}: {new} more identical')
with open(g.R/'tools/git.lock','w') as l: g.fcntl.flock(l,2); g.git('add','-A','--',f,'include'); g.git('commit','-q','-m',f'{f}: {new} more functions byte for byte')
print(f'{new} more identical, {len(gain)} better, {sum(M[a][0] for a in S)} of {len(S)}')
