"""shp.py NAME FILE [lo hi]: the places where the shape differs (registers hidden), as blocks: ours | the original's"""
import sys; from tryv import *
from op import seqs,norm
import difflib
n,f=sys.argv[1:3]; lo,hi=(int(x,0) for x in sys.argv[3:5]) if len(sys.argv)>4 else (0,1<<30)
v,a,b=seqs((n,'shp'),open(f).read()); print(v[:90])
s=difflib.SequenceMatcher(None,[norm(x) for x in a],[norm(x) for x in b],False)
for o,i1,i2,j1,j2 in s.get_opcodes():
    if o=='equal' or not lo<=j1*4<hi: continue
    print(f'--- ours {i1*4:x} orig {j1*4:x} (-{i2-i1} +{j2-j1})'); 
    for k in range(max(i2-i1,j2-j1)): print('    %-36s %s'%(a[i1+k] if i1+k<i2 else '',b[j1+k] if j1+k<j2 else ''))
