"""done.py NAME TAG WAS "why": land a matching variant. Uses plain C when that matches; keeps the description, less its old mismatch notes."""
import sys,subprocess
from land import *
from tryv import one
N,tag,was,why=sys.argv[1:5]; drops=[(x,'') for x in sys.argv[5:]]
t=open(f'{S}/{N}/{tag}/{N}.c').read()
c=t.replace('#define BUILT_AS_CXX\n','')
if c!=t:
    r=one((N,'finc'),c)[1]
    if r.startswith('MATCH'): t=c
    else: why+=', and it is built as C++'
else: r=''
v=one((N,'fin'),t)[1]; print(v,'| as C:',r[:40]); assert v.startswith('MATCH')
h=old(N); m=re.match(r'\w+ (0x\w+):?\s*',h); d=h[m.end():]
d=re.sub(r'^UNCHECKED \(match_check\.py: NO MATCH.*?\)\.\s*','',d)
for a,b in drops:
    i=d.index(a); d=d[:i]
print(d[:600]); land(N,'fin',m[1],why,d[0].upper()+d[1:],int(was))
