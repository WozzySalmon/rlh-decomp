"""cmpn.py NAME FILE [ctx]: side by side, exact, with context"""
import sys; CMA=sys.argv[1:]; sys.argv=['x']
from argo import *
a,F=ours(open(CMA[1]).read(),CMA[0]); b=orig(CMA[0],mc.instruction_counts().get(F),(-99999,-99999)); x,y=[N(z) for z in a],[N(z) for z in b]
for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,False).get_opcodes():
    if o=='equal':
        for k in range(i2-i1): print('%4x %-34s'%((j1+k)*4,b[j1+k]))
    else:
        for k in range(max(i2-i1,j2-j1)): print('%4x %-34s | %s'%((j1+k)*4 if j1+k<j2 else 0,b[j1+k] if j1+k<j2 else '',a[i1+k] if i1+k<i2 else ''))
print(dist(x,y))
