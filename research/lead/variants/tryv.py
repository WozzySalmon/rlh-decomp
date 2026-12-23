"""tryv.py: try many versions of a function at once (2026-12-23). In a script beside this one:

    from vh import *                       # src(), rep(), cut(), put(), arms() and the usual inline helpers
    V = {("NAME", "a"): text, ...}         # whole files, from src("NAME")
    sweep(V)                               # compiles all, match_checks one of each distinct result, prints the best
    run(V, True)                           # every one, with the words that differ

The versions are written to build/variants/NAME/TAG/NAME.c. src/ is never touched."""
import os,sys,subprocess,re,shutil
from concurrent.futures import ThreadPoolExecutor
ROOT=os.path.abspath(os.path.join(os.path.dirname(__file__),'..','..','..')); S=ROOT+'/build/variants'
ENV=dict(os.environ); ENV.setdefault('RLH_DATA','/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)')
CXX=re.compile(r'^#define BUILT_AS_CXX\b',re.M)
def as_cxx(t):
    """The same text built as C++ (rlh.h's BUILT_AS_CXX)."""
    i=t.index('*/')+3; return t if CXX.search(t) else t[:i]+'#define BUILT_AS_CXX\n'+t[i:]
def src(n): return open(f'{ROOT}/src/{n}.c').read()
def rep(t,*prs):
    for a,b in prs:
        assert t.count(a)>=1,('not found',a[:80]); t=t.replace(a,b)
    return t
def one(k,t,show=False):
    n,tag=k; d=f'{S}/{n}/{tag}'; os.makedirs(d,exist_ok=True); p=f'{d}/{n}.c'; open(p,'w').write(t)
    r=subprocess.run([sys.executable,'scripts/match_check.py','-j','1']+(['--show'] if show else [])+[p],cwd=ROOT,env=ENV,capture_output=True,text=True,timeout=100)
    o=r.stdout+r.stderr; m=re.search(r': (MATCH|NO MATCH|WRONG ADDRESS|BROKEN|UNCHECKED ADDRESS)[^\n]*',o)
    return k,(m.group(0)[2:] if m else 'ERR '+o[-300:]),o
def cc(k,t):
    import hashlib
    n,tag=k; d=f'{S}/{n}/_{tag}'; os.makedirs(d,exist_ok=True); p=f'{d}/{n}.c'; open(p,'w').write(t); D=f'{ROOT}/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee'
    cpp=f'{D}/{os.listdir(D)[0]}/cpp'
    r=subprocess.run([cpp,'-lang-c',f'-I{ROOT}/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',p,'-o',f'{d}/{n}.i'],capture_output=True)
    u,fl=f'{d}/{n}.i','-Werror-implicit-function-declaration'
    if CXX.search(t):   # built as C++, as scripts/build.sh does
        i=open(u).read(); u,fl=f'{d}/{n}.cc','-fno-exceptions -fno-rtti'; open(u,'w').write('extern "C" {\n'+i+'\n}\n')
    r=subprocess.run([f'{ROOT}/scripts/cc.sh','ee-gcc2.9-991111','-O2 -G8 '+fl,u,f'{d}/{n}.o'],env=dict(ENV,CC_S_ONLY='1'),capture_output=True,text=True)
    try: s=open(f'{d}/{n}.s').read()
    except OSError: s='ERR'+r.stderr[-200:]
    s='\n'.join(l for l in s.split('\n') if not l.lstrip().startswith(('.file','#')))
    shutil.rmtree(d,ignore_errors=True)
    return k,hashlib.md5(s.encode()).hexdigest() if not s.startswith('ERR') else s
def sweep(V,width=16,top=5):
    """run() over many variants: compile all, check one of each distinct result, print the best TOP per function."""
    with ThreadPoolExecutor(width) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    first={}
    for k,h in hs:
        first.setdefault((k[0],h),k)
    print(len(V),'variants,',len(first),'distinct',[h for (n,h) in first if h.startswith('ERR')][:3])
    with ThreadPoolExecutor(width) as ex: rs=list(ex.map(lambda k:one(k,V[k]),[k for (n,h),k in first.items() if not h.startswith('ERR')]))
    def key(r):
        m=re.search(r'\((\d+) word',r[1]); return (r[0][0],0 if r[1].startswith('MATCH') else int(m.group(1)) if m else 999)
    c={}
    for k,v,o in sorted(rs,key=key):
        c[k[0]]=c.get(k[0],0)+1
        if c[k[0]]<=top: print(k[0],k[1],v[:110])
def run(V,show=False,width=14):
    with ThreadPoolExecutor(width) as ex: rs=list(ex.map(lambda kv:one(kv[0],kv[1],show),V.items()))
    def key(r):
        m=re.search(r'\((\d+) word',r[1]); return (r[0][0],0 if r[1].startswith('MATCH') else int(m.group(1)) if m else 999)
    for k,v,o in sorted(rs,key=key):
        print(k[0],k[1],v[:150])
        if show: print('\n'.join(l for l in o.split('\n') if l.startswith('!')))
    return rs
