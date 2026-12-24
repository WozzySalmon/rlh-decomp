"""cd.py NAME:TAG: ad.py's differences less those that only name another saved register"""
import subprocess,sys,re
o=subprocess.run([sys.executable,'ad.py',sys.argv[1],'60000'],capture_output=True,text=True).stdout
blk=[];cur=None
for l in o.split('\n'):
    if l.startswith('---'): cur=[l]; blk.append(cur)
    elif cur is not None: cur.append(l)
def norm(x): return re.sub(r'\b0x[0-9a-f]{3,}\b','ADR',re.sub(r'\bs[0-8]\b','S',x)).strip()
for b in blk:
    L=[norm(l[:44]) for l in b[1:]]; R=[norm(l[44:]) for l in b[1:]]
    L=[x for x in L if x];R=[x for x in R if x]
    if L!=R: print('\n'.join(x[:84] for x in b if x.strip()))
