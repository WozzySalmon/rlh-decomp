"""ghost.py: which insns are alive in the second scheduler's dump but print nothing (no-op moves, uses, clobbers), over all of src"""
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
S=os.getcwd(); R='/root/projects/rlh/rlh-decomp/src/'
def one(f):
    n=f[:-2]; d=f'w/gh/{n}'
    subprocess.run(['./dmp.sh',R+f,d],capture_output=True)
    out=[]
    for e in ('a.i','a.cc'):
        try: t=open(f'{d}/{e}.sched2').read()
        except OSError: continue
        for m in re.finditer(r'\n\(insn(?:/\w+)* (\d+) \d+ \d+ (.*?)\n\n',t,re.S):
            b=' '.join(m.group(2).split())
            k=re.match(r'\(set \(reg(?:/\w)*:(\w+) (\d+) \w+\) \(reg(?:/\w)*:(\w+) (\d+) \w+\)\)',b)
            if k and k.group(2)==k.group(4): out.append(('noop',b[:110]))
            elif b.startswith('(use') or b.startswith('(clobber'): out.append(('use' if b.startswith('(use') else 'clob',b[:110]))
            elif re.match(r'\(parallel|\(set',b) is None and not b.startswith('(asm') : out.append(('other',b[:80]))
    subprocess.run(['rm','-rf',d])
    return n,out
fs=sorted(f for f in os.listdir(R) if f.endswith('.c'))
a,b=int(sys.argv[1]),int(sys.argv[2])
from collections import Counter
C=Counter(); ex={}
with ThreadPoolExecutor(22) as p:
    for n,o in p.map(one,fs[a:b]):
        for k,s in o:
            q=(k,re.sub(r'\d+','N',s)[:70]); C[q]+=1; ex.setdefault(q,[]).append((n,s))
for q,c in C.most_common(40): print(c,q,ex[q][0],ex[q][-1][0])
