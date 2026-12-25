"""od.py FILE START END: our camera_track's instructions between two offsets (hex)"""
import sys; A=sys.argv[1:]; sys.argv=['x']
from rel import *
a,F=ours(open(A[0]).read(),'camera_track'); s,e=int(A[1],16)//4,int(A[2],16)//4
for i in range(s,e,4): print('  '.join('%x %-28s'%(k*4,a[k]) for k in range(i,min(i+4,e))))
