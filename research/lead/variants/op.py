"""op.py: osweep(V) ranks by the instructions with registers left out (op + stack slot / constant), then prints; op.py NAME:TAG shows that diff"""
import sys,difflib
from tryv import *
def seqs(k,t=None):
    n,tag=k; t=t or open(f'{S}/{n}/{tag}/{n}.c').read(); k,v,o=one(k,t,True); a=[];b=[]
    for l in o.split('\n'):
        m=re.match(r'[ !]\s([0-9a-f]{4})\s+(.*)$',l)
        if not m: continue
        r=m[2]
        if 'ours' in r and 'target' in r:
            x,y=re.match(r'ours (.*?)\s+target (.*)$',r).groups() if re.match(r'ours (.*?)\s+target (.*)$',r) else (r,r)
        else: x=y=r.strip()
        a.append(x.strip()); b.append(y.strip())
    return v,a,b
def norm(x):
    x=re.sub(r'0x[0-9a-f]{3,}$','T',x) if re.match(r'(b|j)',x) else x
    x=re.sub(r'^(lui \w+),0x\w+$',r'\1,K',x) if not re.match(r'lui at,0x(3|4[0-3]|b|c)',x) or re.match(r'lui at,0x4[01]$',x) else x
    x=re.sub(r'-?\d+\(gp\)','G(gp)',x); x=re.sub(r'^jal .*','jal',x); x=re.sub(r'^(addiu \w+,\w+),(0|-?\d{4,})$',r'\1,K',x); x=re.sub(r'(\w+),(-?\d{4,}|[04])\((v0|v1|a[0-3]|at)\)$',r'\1,K(R)',x)
    x=re.sub(r'\$f\d+','F',x); x=re.sub(r'\b(a[0-3]|v[01]|t\d|s\d|zero|at)\b(?!\))','R',x); return re.sub(r'\((?!sp|gp)\w+\)','(R)',x)
def score(k,t):
    v,a,b=seqs(k,t)
    if v.startswith('MATCH'): return k,0,v
    s=difflib.SequenceMatcher(None,[norm(x) for x in a],[norm(x) for x in b],autojunk=False)
    return k,sum(max(i2-i1,j2-j1) for o,i1,i2,j1,j2 in s.get_opcodes() if o!='equal'),v
def osweep(V,top=10):
    with ThreadPoolExecutor(16) as ex:
        hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
        for k,h in hs: f.setdefault(h,k)
        print(len(V),'variants',len(f),'distinct',[h for h in f if h.startswith('ERR')][:2])
        rs=list(ex.map(lambda k:score(k,V[k]),[k for h,k in f.items() if not h.startswith('ERR')]))
    for r in sorted(rs,key=lambda r:r[1])[:top]: print(r[0][1],'ops',r[1],r[2][:60])
if __name__=='__main__':
    n,t=sys.argv[1].split(':'); v,a,b=seqs((n,t)); print(v)
    s=difflib.SequenceMatcher(None,[norm(x) for x in a],[norm(x) for x in b],autojunk=False)
    for o,i1,i2,j1,j2 in s.get_opcodes():
        if o=='equal': continue
        print(f'--- ours {i1*4:x} orig {j1*4:x}')
        for q in range(max(i2-i1,j2-j1)): print('  ',(a[i1+q] if q<i2-i1 else '').ljust(36),b[j1+q] if q<j2-j1 else '')
