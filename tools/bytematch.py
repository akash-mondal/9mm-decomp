"""bytematch.py OUT: progress report for bytematch.dev in objdiff's report format.
"Matched" = our C++ compiled with the compiler of the original (Apple GCC 4.2.1 build 5666.3, -Os -mtune=core2) gives exactly the bytes of the original function;
addresses of calls and data are compared by what they point to. The fuzzy percentage is the share of equal instructions.
A unit is one original source file, recovered from the order of the functions (tu.py); the files of the open-source libraries come from their releases (linklib.py, units.py). "Complete" = link.py or linklib.py put the whole file, compiled from one C++ text, back into the
program: all functions, start-up routine, templates, tables, exception tables and unwind entries at their original addresses, everything identical.
What passed the behaviour test but does not match yet goes to functional.json: high = every branch ran and matched, medium = some branches were not reached, low = not run by the test."""
import sys,os,re,json,sqlite3,struct,collections
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import nine as g,m9,units; t9=g.t9; todo=g.todo
GI='/dev/shm/9mm/guard/src/include'
if os.path.exists(GI+'/all.h'): g.INC[1]=GI
def one(x):
    f,A=x
    try: return m9.match(g.SRC/f,g.INC[1],A)
    except Exception: return {}
def measures(F,units=1,done=0,lk=0,data=0):
    c=sum(x['size'] for x in F); m=sum(x['size'] for x in F if x['fuzzy_match_percent']==100); fz=sum(x['size']*x['fuzzy_match_percent'] for x in F); k=sum(x['fuzzy_match_percent']==100 for x in F); p=lambda a,b:100*a/b if b else 0
    return dict(fuzzy_match_percent=fz/c if c else 0,total_code=str(c),matched_code=str(m),matched_code_percent=p(m,c),total_data='0',matched_data='0',matched_data_percent=0,total_functions=len(F),matched_functions=k,matched_functions_percent=p(k,len(F)),complete_code=str(lk),complete_code_percent=p(lk,c),complete_data='0',complete_data_percent=0,total_units=units,complete_units=done)
CAT={'game':'Game code','engine':'Engine and middleware','templates':'Files with only templates and start-up code','library':'Libraries and compiler-made code'}
def main(out):
    I=t9.info(); d=g.W(); rows={r['addr']:r for r in d.execute('select addr,cls,state,file from fn')}; done={a:r for a,r in rows.items() if r['state'] in('pass','partial','untested')}
    L=collections.defaultdict(list); [L[r['file']].append(a) for a,r in done.items()]; m9.image(0,1); m9.tree(g.INC[1]); Q={}
    import m9all # the results of the recheck; compiles only what has changed since
    for _,o in m9all.refresh(d)[0].values(): Q.update({a:(100 if x[0] else min(99.9,100*x[1])) for a,x in o.items()})
    try: same=set(json.load(open(t9.R+'/notes/same.json')))
    except OSError: same=set()
    import glob
    for q in glob.glob(t9.R+'/notes/*_same.json'): same|={int(a) for a in json.load(open(q))}   # lists made by a tool that compares whole files: libs.py (open-source libraries) and others
    for a in same: Q[a]=100
    M={a for a,x in Q.items() if x==100}
    FL=units.files(); LK={x['start'] for x in FL if x['linked']}; OF={}; seen=collections.Counter(); NM={}; TREE={}
    for x in FL:
        for a in x['functions']:
            OF[a]=x['start']
            if x['linked'] and x['kind'] in('library','gameswf'): Q[a]=100; M.add(a) # every byte of the file was compared by linklib.py
        n=re.sub(r'[^\w./:-]','_',x['name']).replace('::','/').strip('_./') or 'file'; seen[n]+=1; NM[x['start']]=n if seen[n]==1 else f"{n}_{x['start']:x}"
        if x['name'].split('/')[0] in('gameswf','tinyxml'): TREE[x['start']]='libs/'+x['name']
    U=collections.defaultdict(list); K={}; P={}; fun=[]
    for a in I['A']:
        r=rows.get(a); c=todo.cls(a); cl=re.sub(r'[^\w:]','_',r['cls'] if r and r['cls'] else '') if r else ''
        lib=bool(r) and cl.split('::')[0] in('glitch','gameswf','vox','slim','boost','tinyxml','iaabbox','irr')
        k='engine' if lib else 'game' if r else 'templates' if c=='template/inline' else 'library'
        u=OF[a]; K.setdefault(u,collections.Counter())[k]+=I['NEXT'][a]-a if k!='templates' else 0
        if a in done: P[u]='src/'+done[a]['file']; fun.append({'name':I['F'][a][0],'confidence':{'pass':'high','partial':'medium'}.get(done[a]['state'],'low')})
        z=I['NEXT'][a]-a; U[u].append({'name':I['F'][a][0],'size':z,'fuzzy_match_percent':Q.get(a,0),'metadata':{'demangled_name':g.dem(a)[:300],'virtual_address':str(a)},'address':str(a)})
    K={u:(c.most_common(1)[0][0] if sum(c.values()) else 'templates') for u,c in K.items()}; ST={int(k):v for k,v in json.load(open(t9.R+'/notes/start.json')).items()} if os.path.exists(t9.R+'/notes/start.json') else {}; P.update({u:'src/'+p for u,p in ST.items() if u not in P}); P.update(TREE); SZ=lambda u:sum(x['size'] for x in U[u]); units=[]
    for u in sorted(U):
        F=[dict(x,size=str(x['size'])) for x in U[u]]; m={'complete':u in LK,'progress_categories':[K[u]]}
        if u in P: m['source_path']=P[u]
        units.append({'name':K[u]+'/'+NM[u],'measures':measures(U[u],1,int(u in LK),SZ(u) if u in LK else 0),'sections':[],'functions':F,'metadata':m})
    cats=[{'id':k,'name':n,'measures':measures([x for u in U if K[u]==k for x in U[u]],sum(K[u]==k for u in U),sum(K[u]==k for u in LK),sum(SZ(u) for u in LK if K[u]==k))} for k,n in CAT.items()]
    os.makedirs(out,exist_ok=True); rep={'measures':measures([x for F in U.values() for x in F],len(U),len(LK),sum(map(SZ,LK))),'units':units,'version':2,'categories':cats}
    json.dump(rep,open(out+'/report.json','w'),separators=(',',':')); fun=[x for x,a in zip(fun,[a for a in I['A'] if a in done]) if a not in M]
    json.dump({'functions':fun},open(out+'/functional.json','w'),indent=0); print(rep['measures']); print(len(M),'byte for byte;',collections.Counter(x['confidence'] for x in fun)); [print(c['name'],c['measures']['total_functions'],c['measures']['total_code']) for c in cats]
if __name__=='__main__': main(sys.argv[1])
