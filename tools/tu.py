"""tu.py: the original source files (translation units) of the program, recovered from the order of its functions.
The linker put object after object; inside an object GCC 4.2 writes the ordinary functions, then the start-up routine (__GLOBAL__I_...), then the
weak functions (templates, inline). So a new file starts with every ordinary function that follows a start-up routine or a weak function;
A start-up routine after weak functions still belongs to the file before it, if that has none yet: every file that includes the engine has exactly one.
Where neither is in between, a debug entry (N_SO) or a change of the class tells it.
  tu.py            table; writes notes/tu.json: [{id,start,end,name,strong:[addr],weak:[addr],init,sure}]"""
import sys,os,re,json,struct,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import t9,nine as g
def symbols():
    d=open(t9.R+'/game/9mm','rb').read(); p=28; Y=[]
    for _ in range(struct.unpack_from('<I',d,16)[0]):
        c,s=struct.unpack_from('<2I',d,p)
        if c==2: so,ns,st,_=struct.unpack_from('<4I',d,p+8)
        p+=s
    for k in range(ns):
        x,t,sec,desc,v=struct.unpack_from('<IBBHI',d,so+12*k); Y.append((t,sec,desc,v,d[st+x:d.index(b'\0',st+x)].decode('latin1')))
    return Y
def units():
    Y=symbols(); I=t9.info(); A=I['A']; weak=set(); SO={}; cur=None
    for t,sec,desc,v,n in Y:
        if t in(14,15,30,31) and sec==1 and desc&0x80: weak.add(v)
        if t==100: cur=n if n and not n.endswith('/') else None
        if t==36 and n and cur: SO[v]=os.path.basename(cur)
    def cls(a):
        n=g.dem(a); n=re.sub(r'\(.*','',re.sub(r'<.*','',n)).replace('(anonymous namespace)','anon'); p=n.split('::'); return '::'.join(p[:-1])
    U=[]; u=None; last=None
    mine=lambda u,a:not u['init']
    for a in A:
        n=I['F'][a][0]; w=a in weak; ini=n.startswith('__GLOBAL__'); so=SO.get(a)
        kind='init' if ini or '__static_initialization_and_destruction' in n else 'weak' if w else 'strong'
        new=u is None or kind!='weak' and last=='weak' or last=='end' and kind!='weak' or so!=u['so'] and (so or u['so']) and kind!='weak'
        if new and kind=='init' and last=='weak' and u is not None and not so and mine(u,a): new=False
        if not new and kind=='strong' and last=='strong' and not so:
            c=cls(a); p=u['cl']
            if c and p and c!=p and c not in u['cs'] and not c.startswith(p+'::') and not p.startswith(c+'::'): u['guess'].append(a)
        if new: u=dict(start=a,strong=[],weak=[],init=[],so=so,cl='',cs=set(),guess=[]); U.append(u)
        u[kind].append(a); c=cls(a)
        if kind=='strong' and c: u['cl']=c; u['cs'].add(c)
        last='end' if ini else kind
    for i,u in enumerate(U):
        u['end']=U[i+1]['start'] if i+1<len(U) else I['NEXT'][A[-1]]; c=collections.Counter(cls(a) for a in u['strong']); c.pop('',None)
        ini=next((I['F'][a][0] for a in u['init'] if I['F'][a][0].startswith('__GLOBAL__')),'')
        u['name']=u['so'] or (c.most_common(1)[0][0] if c else '') or (g.t9.dem([ini[13:]])[0] if ini and hasattr(g.t9,'dem') else ini[13:]) or I['F'][u['start']][0]; u['id']=i; u.pop('cs'); u.pop('cl')
    return U
if __name__=='__main__':
    U=units(); d=g.W(); B={r['addr']:r['bm'] or 0 for r in d.execute('select addr,bm from fn')}; N=t9.info()['NEXT']
    json.dump(U,open(t9.R+'/notes/tu.json','w'))
    print(len(U),'files;',sum(len(u['strong']) for u in U),'strong',sum(len(u['weak']) for u in U),'weak;',sum(bool(u['guess']) for u in U),'with a change of class inside')
    c=collections.Counter()
    for u in U:
        Q=[a for a in u['strong']+u['weak'] if a in B]; u['open']=[a for a in Q if B[a]<1]; u['other']=[a for a in u['strong']+u['weak'] if a not in B]
        c['all ours identical' if not u['open'] and Q else 'none of ours' if not Q else '1-2 open' if len(u['open'])<3 else 'more open']+=1
    print(c)
    for u in sorted(U,key=lambda u:(len(u['open']),-(u['end']-u['start'])))[:60]:
        if u['strong'] and any(a in B for a in u['strong']): print(hex(u['start']),u['end']-u['start'],u['name'][:50],'strong',len(u['strong']),'weak',len(u['weak']),'init',len(u['init']),'open',len(u['open']),'other',len(u['other']),'guess',len(u['guess']))
