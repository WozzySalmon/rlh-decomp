"""side.py NAME FILE lo hi [shift]: ours and the original side by side from lo to hi (original offsets), aligned by op"""
import sys,difflib
from tryv import *
from op import seqs,norm
n,f,lo,hi=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4],16)
v,a,b=seqs((n,'side'),open(f).read()); print(v)
s=difflib.SequenceMatcher(None,[norm(x) for x in a],[norm(x) for x in b],False)
for o,i1,i2,j1,j2 in s.get_opcodes():
    for q in range(max(i2-i1,j2-j1)):
        j=j1+q if q<j2-j1 else j2
        if lo<=j*4<hi:
            x=a[i1+q] if q<i2-i1 else ''; y=b[j1+q] if q<j2-j1 else ''
            print(f'{j*4:4x} {" " if x==y else "!"} {x:34}{y}')
