import sys,os,re,subprocess,time
from concurrent.futures import ThreadPoolExecutor
ROOT='/root/projects/rlh/rlh-decomp'
NM=open('left51.txt').read().split(); NM=NM[int(sys.argv[1])::int(sys.argv[2])]
FL=['','-fno-gcse','-fno-rerun-cse-after-loop','-fno-schedule-insns','-fno-schedule-insns2','-fno-strength-reduce','-fno-rerun-loop-opt','-fno-caller-saves','-fno-force-mem','-fno-expensive-optimizations','-fno-regmove','-O3','-Os','-fno-cse-follow-jumps','-fno-cse-skip-blocks','-fno-thread-jumps','-fno-strict-aliasing']
def go(a):
    n,f=a; e=dict(os.environ,CFLAGS_EXTRA=f)
    o=subprocess.run([sys.executable,'scripts/match_check.py','-j','1',f'src/{n}.c'],cwd=ROOT,env=e,capture_output=True,text=True).stdout
    o='\n'.join(l for l in o.split('\n') if f': {n}: ' in l); m=re.search(r'\((\d+) word',o); return n,f,0 if re.search(r': MATCH',o) else int(m[1]) if m else -1
with ThreadPoolExecutor(int(sys.argv[3])) as ex: R=list(ex.map(go,[(n,f) for n in NM for f in FL]))
D={}
for n,f,w in R: D.setdefault(n,{})[f]=w
for n,d in D.items():
    b=d['']; print(n,b,{f:w for f,w in d.items() if w!=b and w<b+0 and w>=0})
