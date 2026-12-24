import sys
from tryv import *
a,lo,hi=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16)
n,t=a.split(':'); k,v,o=one((n,t),open(f'{S}/{n}/{t}/{n}.c').read(),True); print(a,v)
for l in o.split('\n'):
    m=re.match(r'[ !]\s([0-9a-f]{4})\s',l)
    if m and lo<=int(m[1],16)<=hi: print(l[:95])
