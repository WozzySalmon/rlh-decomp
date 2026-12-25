"""sbs.py LO HI [FILE]: original (from offset LO) beside ours, aligned"""
import sys
lo,hi=int(sys.argv[1],16)//4,int(sys.argv[2],16)//4; f=sys.argv[3] if len(sys.argv)>3 else 'SR.c'
from ru import *
a,F=ours(open(f).read(),'script_run_actions'); b=orig('script_run_actions',NW)
s=difflib.SequenceMatcher(None,[hid(z) for z in a],[hid(z) for z in b],False)
for o,i1,i2,j1,j2 in s.get_opcodes():
    for q in range(max(i2-i1,j2-j1)):
        i,j=i1+q,j1+q
        J=j if j<j2 else j2
        if lo<=J<hi: print('%-5s %-32s %s %-5s %s'%('%x'%(i*4) if i<i2 else '',a[i] if i<i2 else '',' ' if o=='equal' else '!','%x'%(j*4) if j<j2 else '',b[j] if j<j2 else ''))
