"""al.py: sweep by the aligned count (adiff), for versions still shifted. asweep(V)"""
from tryv import *
def aone(k,t):
    n,tag=k; k,v,o=one(k,t)
    if v.startswith(('MATCH','WRONG ADDRESS')): return k,0,0,v
    r=subprocess.run([sys.executable,'scripts/adiff.py',f'{S}/{n}/{tag}/{n}.c',n],cwd=ROOT,env=ENV,capture_output=True,text=True)
    m=re.search(r'(\d+) in place, (\d+) aligned',r.stdout)
    return k,int(m[2]) if m else 9999,int(m[1]) if m else 9999,v
def asweep(V,top=8,width=16):
    with ThreadPoolExecutor(width) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    first={}
    for k,h in hs: first.setdefault(h,k)
    er=[h for h in first if h.startswith('ERR')]; print(len(V),'variants',len(first),'distinct',er[:2])
    with ThreadPoolExecutor(width) as ex: rs=list(ex.map(lambda k:aone(k,V[k]),[k for h,k in first.items() if not h.startswith('ERR')]))
    for r in sorted(rs,key=lambda r:(r[1],r[2]))[:top]: print(r[0][1],'aligned',r[1],'in place',r[2],r[3][:60])
def put(N,t,tag='fin0'): print(one((N,tag),t)[1])
