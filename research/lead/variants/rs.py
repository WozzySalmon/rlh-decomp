"""rs.py: rsweep(V, lo, hi): rank variants by the words that differ in bytes lo..hi (links hidden), then overall"""
from tryv import *
from op import seqs
def rsweep(V,lo,hi,top=6,width=20):
    R_=lambda x:re.sub(r'-?\d+\(|0x\w+$|-?\d{4,}','#(',x)
    with ThreadPoolExecutor(width) as ex:
        hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
        for k,h in hs: f.setdefault(h,k)
        er=[h for h in f if h.startswith('ERR')]
        def go(k):
            v,a,b=seqs(k,V[k]); m=re.search(r'\((\d+) word',v); w=int(m[1]) if m else (0 if v.startswith('MATCH') else 999)
            if v.startswith(('MATCH','WRONG')): return (0,0),k[1],v[:80]   # seqs gives no lines for a match
            if not a: return (999,999),k[1],v[:80]
            return (sum(R_(x)!=R_(y) for x,y in zip(a[lo//4:hi//4],b[lo//4:hi//4])),w),k[1],v[:60]
        R=sorted(ex.map(go,[k for h,k in f.items() if not h.startswith('ERR')]))
    print(len(V),'variants',len(f),'distinct',er[:1])
    for r in R[:top]: print(r)
    return R
