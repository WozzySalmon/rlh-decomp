"""lk.py: show(k, V, lo, hi, shift): ours and the original side by side"""
from op import seqs
def show(k,V,lo,hi,sh=0,per=4):
    v,a,b=seqs(k,V[k]); print(k[1],v[:60])
    for x in range(lo//4,hi//4,per): print(f'{x*4:x}','  '.join(q.ljust(19) for q in a[x-sh:x-sh+per]),' | ','  '.join(q.ljust(19) for q in b[x:x+per]))
