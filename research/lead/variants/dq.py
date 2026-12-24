import sys
from op import *
v,a,b=seqs((sys.argv[1],sys.argv[2])); print(v)
R=lambda x:re.sub(r'-?\d+\(|0x\w+$|-?\d{4,}','#(',x)
for i in range(min(len(a),len(b))):
    if R(a[i])!=R(b[i]) or (a[i]!=b[i] and 'sp' in a[i]): print(hex(i*4),a[i].ljust(30),b[i])
