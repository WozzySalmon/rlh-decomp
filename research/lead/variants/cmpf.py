"""cmpf.py NAME FILE [lo hi]: aligned diff, links hidden and registers renamed by first use shown raw"""
import sys
from op import seqs,norm
from tryv import *
import difflib
def cmpf(n,t,lo=0,hi=1<<30,ctx=0):
    v,a,b=seqs((n,'cmpf'),t); print(v[:110])
    A=[norm(x) for x in a]; B=[norm(x) for x in b]; c=0
    for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,False).get_opcodes():
        if o=='equal' or j2*4<lo or j1*4>hi: continue
        print(f'--- ours {i1*4:x} orig {j1*4:x}')
        for q in range(max(i2-i1,j2-j1)): print('  ',(a[i1+q] if q<i2-i1 else '').ljust(34),b[j1+q] if q<j2-j1 else ''); c+=1
    print('lines',c)
if __name__=='__main__':
    lo,hi=(int(x,16) for x in sys.argv[3:5]) if len(sys.argv)>4 else (0,1<<30)
    cmpf(sys.argv[1],open(sys.argv[2]).read(),lo,hi)
