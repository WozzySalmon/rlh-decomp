"""dif.py NAME FILE [ctx]: only the differing stretches, real addresses"""
import sys; A=sys.argv[1:]; sys.argv=['x']
from rel import *
n=A[0]; c=int(A[2]) if len(A)>2 else 5
a,F=ours(open(A[1]).read(),n); b=orig(n,mc.instruction_counts().get(F),(-99999,-99999))
h=lambda z:re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z)
s=difflib.SequenceMatcher(None,[h(z) for z in a],[h(z) for z in b],False); T=0
P=[]
for o,i1,i2,j1,j2 in s.get_opcodes():
    if o=='equal':
        P+=[(i1+q,j1+q,' ') for q in range(i2-i1)]
    else:
        for q in range(max(i2-i1,j2-j1)): P.append((i1+q if i1+q<i2 else None,j1+q if j1+q<j2 else None,'!'))
D=[k for k,p in enumerate(P) if p[2]=='!' and not (p[0] is not None and p[1] is not None and 'STR' in a[p[0]])]
print(len(a),len(b),'differences',len(D)); last=-9
for k,p in enumerate(P):
    if any(abs(k-d)<=c for d in D):
        if k!=last+1: print('   ...')
        last=k; print('%-5s %-34s %s %-5s %s'%('%x'%(p[0]*4) if p[0] is not None else '',a[p[0]] if p[0] is not None else '',p[2] if k in D else ' ','%x'%(p[1]*4) if p[1] is not None else '',b[p[1]] if p[1] is not None else ''))
