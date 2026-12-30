# todo.py: which functions people have to write, and which come from the compiler, the standard library or official library sources
import t9,json,re,collections,os
R=t9.R; I=t9.info()
L={}
for x in json.load(open(R+"/libs/libs.json")): L[x["addr"]]=x
S={x["address"] for x in json.load(open(R+"/stl/std_functions.json"))}
FN={x[0]:x[3] for x in json.load(open(R+"/notes/funcs.json"))}
UP={"DDHidLib","Lua","Musepack","TinyXML","freetype","libpng","stb_vorbis","zlib","Boost"}
def cls(a):
    n=I["F"][a][0]; d=FN.get(a) or n; w=a in I["W"]
    if a in L and L[a]["lib"] in UP: return "official library"
    if re.search(r"_GLOBAL__|static_initialization_and_destruction",n): return "static init"
    if n.startswith("__ZTv") or n.startswith("__ZTh") or n.startswith("__ZTc"): return "thunk"
    if n.startswith("-[") or n.startswith("+["): return "objc"
    if re.match(r"__ZN?K?S[tabsiod]",n) or re.match(r"__ZNK?St|__ZNK?9__gnu_cxx|__ZN9__gnu",n) or a in S: return "std"
    if re.search(r"D0Ev$",n): return "deleting destructor"
    return "template/inline" if w else "own"
if __name__=="__main__":
    C=collections.defaultdict(lambda:[0,0])
    for a in I["A"]: c=C[cls(a)]; c[0]+=1; c[1]+=I["NEXT"][a]-a
    for k,v in sorted(C.items(),key=lambda x:-x[1][1]): print(k,v)
