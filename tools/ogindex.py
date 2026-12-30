"""ogindex.py: hints from the OpenGangstar decompilations (MIT, github.com/OpenGangstar; older and newer games on the same engine) for functions of the same name -> ~/9mm-private/og/hints.json"""
import sys,re,os,csv,glob,json,collections; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import nine as g
OG=str(g.R/'og'); I=g.t9.info(); Q={r['addr'] for r in g.W().execute('select addr from fn')}
norm=lambda s:re.sub(r'([CD])[12](?=E)',r'\1x',s.lstrip('_')); M=collections.defaultdict(set)
for n,a in I['N2A'].items(): M[norm(n)].add(a)
rows=lambda p:list(csv.DictReader([l for l in open(p,errors='replace') if not l.startswith('#')],delimiter='\t'))
NAME={'mv':'Gangstar Miami Vindication (2010)','rio':'Gangstar Rio (2011)','wch':'Gangstar West Coast Hustle (2009)'}
def defs(t):
    """{qualified name without the outer namespaces: [text of the definition]}: walks the scopes, so indented code and members inside classes are found too"""
    c=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S|re.M)
    o=collections.defaultdict(list); S=[]; last=0
    for m in re.finditer(r'[{};]',c):
        i=m.start()
        if m[0]=='{':
            h=c[last:i]; k=None
            if all(x[0] in 'nc' for x in S):
                q=re.sub(r'\b(?:public|private|protected)\s*:(?!:)',' ',h)
                n=re.search(r'\bnamespace\b\s*(\w*)\s*$',q); cl=re.search(r'\b(?:struct|class|union)\s+(?:\w+\s+)*?(\w+)\s*(?::(?!:)[^()]*)?$',q)
                f=re.search(r'((?:\w+\s*::\s*)*(?:~\s*)?\w+|operator\s*[^\s(]+)\s*\(',q)
                if n: k=('n',n[1])
                elif cl and '(' not in q: k=('c',cl[1])
                elif f and not re.search(r'=\s*$',q): k=('f','::'.join([x[1] for x in S if x[0]=='c']+[re.sub(r'\s','',f[1])]),last+len(h)-len(h.lstrip()))
            elif S and S[-1][0]=='n': k=None
            S.append(k or ('x',''))
        elif m[0]=='}' and S:
            k=S.pop()
            if k[0]=='f': o[k[1]].append(t[k[2]:i+1])
        last=i+1
    return o
H={}
for r in('rio','mv','wch'):
    F=rows(f'{OG}/{r}/config/functions.tsv'); ad=collections.defaultdict(list)
    for x in(F if r=='wch' else rows(f'{OG}/{r}/config/symbols.tsv')):
        n=x['symbol'] if r=='wch' else x['name']
        if n.startswith('_Z'): ad[int(x['address'] if r=='wch' else x['value'],16)&~1].append(n)
    D=collections.defaultdict(list)
    for p in glob.glob(f'{OG}/{r}/src/**/*.cpp',recursive=True):
        for k,v in defs(open(p,errors='replace').read()).items(): D[k]+=[(os.path.relpath(p,f'{OG}/{r}'),x) for x in v]
    n=0; sh=set()
    for x in F:
        for s in ad.get(int(x['address'],16)&~1,[]):
            for a in M.get(norm(s),()):
                if a not in Q: continue
                h=H.setdefault(a,{}); f=(x.get('source_file') or '').strip('<>'); sh.add(a)
                if f and f!='unknown' and 'file' not in h: h['file']=f; h['file_from']=NAME[r]; h['pos']=int(x['address'],16)
                q=g.depth0(g.dem(a)).split('(')[0]; c=D.get(q)
                if c and x['status']=='matched' and 'src' not in h and len(c)<4: h['src']='\n'.join(t for _,t in c)[:6000]; h['src_from']=f'{NAME[r]}, {c[0][0]}'; n+=1
    print(r,len(sh),'shared,',n,'new sources')
# the public-domain gameswf of November 2008, the closest ancestor of the Flash code
GD=collections.defaultdict(list)
for p in glob.glob(f'{OG}/gsw/tu-testbed/gameswf/**/*',recursive=True)+glob.glob(f'{OG}/gsw/tu-testbed/base/*'):
    if not p.endswith(('.cpp','.h')): continue
    for k,v in defs(open(p,errors='replace').read()).items(): GD['gameswf::'+k]+=[(os.path.relpath(p,OG+'/gsw'),x) for x in v]
n=0
for a in Q:
    k=re.sub(r'<.*?>','',g.depth0(g.dem(a)).split('(')[0]); c=GD.get(k) if k.startswith('gameswf::') else None
    if c:
        u=[]; [u.append(x) for x in c if x not in u]
        if len(u)<5: H.setdefault(a,{}).update(gsw='\n'.join(x for _,x in u)[:7000],gsw_from=u[0][0]); n+=1
print('gameswf 2008 text for',n,'functions')
B=collections.defaultdict(list)
for a,h in H.items():
    if 'file' in h: B[h['file_from'],h['file']].append((h['pos'],a))
for v in B.values():
    v=[a for _,a in sorted(v)]
    for i,a in enumerate(v): H[a]['near']=[g.depth0(g.dem(b)).split('(')[0] for b in v[max(0,i-3):i+4] if b!=a]
H={a:h for a,h in H.items() if 'src' in h or 'file' in h or 'gsw' in h}; json.dump(H,open(OG+'/hints.json','w'))
S=[a for a,h in H.items() if 'src' in h]; d=g.W(); q=lambda A:sum(I['NEXT'][a]-a for a in A); no={r['addr'] for r in d.execute('select addr from fn where ifnull(bm,0)<1')}
print('with source',len(S),q(S),'bytes; of these not identical yet',len(set(S)&no),q(set(S)&no)); print('with file name',sum('file' in h for h in H.values())); print(collections.Counter(g.dem(a).split('::')[0] for a in S).most_common(15))
