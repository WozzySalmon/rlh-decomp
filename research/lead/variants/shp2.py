"""shp2.py NAME FILE: differences with register numbers and stack offsets left out: the shape alone"""
import sys; SA=sys.argv[1:]; sys.argv=['x']
from rel import *
n=SA[0]; a,F=ours(open(SA[1]).read(),n); b=orig(n,mc.instruction_counts().get(F),(-99999,-99999))
def h(z):
    z=re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z); z=re.sub(r'-?\w+\((sp|gp)\)',r'N(\1)',z)
    z=re.sub(r'\$f\d+','F',z); return re.sub(r'\b(?:a[0-3]|t\d|v[01]|s[0-8])\b','R',z)
A,B=[h(z) for z in a],[h(z) for z in b]; s=difflib.SequenceMatcher(None,A,B,False); T=0
for o,i1,i2,j1,j2 in s.get_opcodes():
    if o!='equal':
        T+=max(i2-i1,j2-j1); print('--- ours %x..%x'%(i1*4,i2*4)); [print('   -',z) for z in a[i1:i2]]; [print('   +',z) for z in b[j1:j2]]
print(len(a),len(b),'shape differences',T)
