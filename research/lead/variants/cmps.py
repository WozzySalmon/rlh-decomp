"""cmpn.py NAME FILE [ctx]: side by side, exact, with context"""
import sys; CMA=sys.argv[1:]; sys.argv=['x']
from argo import *
def hs(z):
    z=re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z); z=re.sub(r'\$f\d+','F',z); z=re.sub(r'-?\w+\((sp|gp)\)',r'N(\1)',z)
    return re.sub(r'\b(?:a[0-3]|t\d|v[01]|s[0-8]|fp)\b','R',z)
a,F=ours(open(CMA[1]).read(),CMA[0]); b=orig(CMA[0],mc.instruction_counts().get(F),(-99999,-99999)); x,y=[hs(z) for z in a],[hs(z) for z in b]
for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,False).get_opcodes():
    if o=='equal':
        for k in range(i2-i1): print('%4x %-34s   %s'%((j1+k)*4,b[j1+k],a[i1+k]))
    else:
        for k in range(max(i2-i1,j2-j1)): print('%4x %-34s | %s'%((j1+k)*4 if j1+k<j2 else 0,b[j1+k] if j1+k<j2 else '',a[i1+k] if i1+k<i2 else ''))
print(dist(x,y))
