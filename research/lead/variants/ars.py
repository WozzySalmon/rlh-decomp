"""ars.py: arsweep(V, lo, hi): rank variants by how much of the original's words lo..hi is missing from ours, aligned
(so an extra instruction before the range doesn't matter): with registers hidden, then with them"""
from tryv import *
from op import seqs,norm
import difflib
def arsweep(V,lo,hi,top=8,width=20,slack=24):
    st=lambda x:re.sub(r',(-?\d+|0x\w+)(\((?!sp))',r',#\2',re.sub(r'(0x[0-9a-f]+|-?\d+)$','#',x)) if re.search(r'\((at|v0|v1|a0|a1|a2|a3|t\d|gp)\)|^lui|^(b|j)|^addiu \w+,\w+,-?\d{3,}$',x) else x
    with ThreadPoolExecutor(width) as ex:
        hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
        for k,h in hs: f.setdefault(h,k)
        er=[h for h in f if h.startswith('ERR')]
        def go(k):
            v,a,b=seqs(k,V[k])
            if v.startswith(('MATCH','WRONG')): return (0,0),k[1],v[:60]
            if not a: return (999,999),k[1],v[:60]
            B=b[lo//4:hi//4]; A=a[max(0,lo//4-slack):hi//4+slack]
            m=lambda F:len(B)-sum(x.size for x in difflib.SequenceMatcher(None,[F(x) for x in A],[F(x) for x in B],False).get_matching_blocks())
            return (m(norm),m(st)),k[1],v[:60]
        R=sorted(ex.map(go,[k for h,k in f.items() if not h.startswith('ERR')]))
    print(len(V),'variants',len(f),'distinct',er[:1])
    for r in R[:top]: print(r)
    return R
