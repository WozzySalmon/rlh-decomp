import sys; sys.path.insert(0,__import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)),'..','variants'))
from tryv import *
import itertools
P=lambda n:open(f'/tmp/rlh-cleanup/plain/{n}.c').read()
def key(v):
    m=re.search(r'\((\d+) word',v); return 0 if v.startswith('MATCH') else .5 if v.startswith('WRONG') else int(m[1]) if m else 999
def sw(V,top=5):
    with ThreadPoolExecutor(18) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    first={}; ng=[]
    for k,h in hs:
        if h.startswith('ERR'): ng.append((k,h[-160:]))
        else: first.setdefault((k[0],h),k)
    print(len(V),'variants',len(first),'distinct',len(ng),'errors',ng[:1])
    with ThreadPoolExecutor(18) as ex: rs=list(ex.map(lambda k:one(k,V[k]),first.values()))
    c={}
    for k,v,o in sorted(rs,key=lambda r:(r[0][0],key(r[1]))):
        c[k[0]]=c.get(k[0],0)+1
        if c[k[0]]<=top: print(k[0],k[1],v[:110])
    return rs
# ---- scoring from the compiler's text alone (thread safe)
import tempfile,difflib,threading
_D=f'{ROOT}/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cpp'; _SN=f'{ROOT}/compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111'
def asm(t,extra=()):
    with tempfile.TemporaryDirectory(dir='/dev/shm') as d:
        open(d+'/a.c','w').write(t)
        r=subprocess.run([_D,'-lang-c','-I'+ROOT+'/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',d+'/a.c','-o',d+'/a.i'],capture_output=True)
        if r.returncode: return None
        cxx=CXX.search(t); f='a.i'
        if cxx: x=open(d+'/a.i').read(); f='a.cc'; open(d+'/a.cc','w').write('extern "C" {\n'+x+'\n}\n')
        try: r=subprocess.run([ROOT+'/compilers/wibo',_SN+('/cc1plus.exe' if cxx else '/cc1.exe'),f,'-O2','-G8','-quiet',*(['-fno-exceptions','-fno-rtti'] if cxx else []),*extra,'-o','a.s'],cwd=d,capture_output=True,text=True,errors='replace',timeout=20)
        except subprocess.TimeoutExpired: return None
        return open(d+'/a.s').read() if r.returncode==0 else None
def keep(s): return [re.sub(r'\$L\w+','L',l) for l in [re.sub(r'\s+',' ',x.split('#')[0].strip()) for x in s.split('\n')] if l and not l.startswith('.') and not re.match(r'\$?L\w*:',l)]
def dist(a,b):
    t=0
    for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
        if o!='equal': t+=max(i2-i1,j2-j1)
    return t
_m=lambda L:[re.sub(r'\$f?\d+','$',l) for l in L]
def scorer(n,ref=None):
    want=keep(asm(ref or src(n))); wm=_m(want)
    def f(t):
        a=asm(t)
        if a is None: return (9999,9999)
        a=keep(a); return (dist(a,want),dist(_m(a),wm))
    return f
def rank(n,V,top=12,ref=None,by=0,width=10):
    f=scorer(n,ref)
    with ThreadPoolExecutor(width) as ex: R=sorted(zip(ex.map(f,V.values()),V),key=lambda r:(r[0][by],r[0][1-by]))
    seen={}; print(len(V),'variants')
    for r in R[:top]: print(r)
    return R
