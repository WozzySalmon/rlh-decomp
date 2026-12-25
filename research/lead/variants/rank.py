from tryv import *
from op import seqs,norm
import difflib
def al(k,V):
    v,a,b=seqs(k,V[k])
    if v.startswith(('MATCH','WRONG')): return (0,0,len(b or []),k[1],v[:70])
    if not a: return (9999,9999,0,k[1],v[:150])
    m=lambda F:len(b)-sum(x.size for x in difflib.SequenceMatcher(None,[F(x) for x in a],[F(x) for x in b],False).get_matching_blocks())
    return (m(norm),m(lambda x:x),len(a),k[1],v[:60])
def rank(V,top=14):
    with ThreadPoolExecutor(20) as ex: R=sorted(ex.map(lambda k:al(k,V),V))
    for r in R[:top]: print(r)
    return R
