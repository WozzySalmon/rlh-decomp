"""sbf.py NAME [FILE] [lo hi]: whole function beside the original, real addresses"""
import sys
A=sys.argv[1:]; 
from rel import *
n=A[0]; f=A[1] if len(A)>1 else f'{R}/src/{n}.c'; lo,hi=(int(A[2],16)//4,int(A[3],16)//4) if len(A)>3 else (0,99999)
a,F=ours(open(f).read(),n); b=orig(n,mc.instruction_counts().get(F),(-33000,-99999))
s=difflib.SequenceMatcher(None,[hid(z) for z in a],[hid(z) for z in b],False)
for o,i1,i2,j1,j2 in s.get_opcodes():
    for q in range(max(i2-i1,j2-j1)):
        i,j=i1+q,j1+q; J=j if j<j2 else j2
        if lo<=J<hi: print('%-5s %-32s %s %-5s %s'%('%x'%(i*4) if i<i2 else '',a[i] if i<i2 else '',' ' if o=='equal' else '!','%x'%(j*4) if j<j2 else '',b[j] if j<j2 else ''))
