"""dv.py NAME TAG: diff with links/relocation offsets hidden"""
import sys
from opt import *
n,t=sys.argv[1:3]; v,a,b=seqs((n,t)); print(v)
strip=lambda x:re.sub(r',(-?\d+|0x\w+)(\((?!sp))',r',#\2',re.sub(r'(0x[0-9a-f]+|-?\d+)$','#',x)) if re.search(r'\((at|v0|v1|a0|a1|a2|a3|t\d|gp)\)|^lui|^(b|j)|^addiu \w+,\w+,-?\d{3,}$',x) else x
A=[strip(x) for x in a]; B=[strip(x) for x in b]
for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,False).get_opcodes():
    if o=='equal': continue
    print(f'--- ours {i1*4:x} orig {j1*4:x}')
    for q in range(max(i2-i1,j2-j1)): print('  ',(a[i1+q] if q<i2-i1 else '').ljust(34),b[j1+q] if q<j2-j1 else '')
