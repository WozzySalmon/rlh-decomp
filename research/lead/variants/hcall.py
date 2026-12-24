"""hcall.py LO HI: hc.climbtext over every near miss (words off LO..HI), smallest functions first"""
from hc import *
import io,contextlib
lo,hi=int(sys.argv[1]),int(sys.argv[2]); L=[]
for l in open(ROOT+'/build/status.tsv').read().split('\n')[1:]:
    c=l.split('\t')
    if len(c)>7 and c[3] in('unchecked','replays-part','replays-all') and c[6].isdigit() and lo<=int(c[6])<=hi and c[4].endswith('/'+c[1]+'.c'): L.append((int(c[7]),c[1]))
def go1(n):
    o=io.StringIO()
    t=src(n); b=aone((n,'hcb'),t); best=(b[1]+b[2],b[2]); log=[best]
    if b[3].startswith('MATCH'): return n,log,'already'
    for r in range(5):
        V=variants(n,t,1500); f={}
        for k,x in V.items():
            h=cc(k,x)[1]
            if not h.startswith('ERR'): f.setdefault(h,k)
        rs=sorted((aone(k,V[k]) for k in f.values()),key=lambda x:(x[1]+x[2],x[2]))
        if not rs or (rs[0][1]+rs[0][2],rs[0][2])>=best: break
        best=(rs[0][1]+rs[0][2],rs[0][2]); t=V[rs[0][0]]; open(f'hcout/{n}.c','w').write(t); log.append((rs[0][0][1],rs[0][1],rs[0][2]))
        if rs[0][3].startswith('MATCH'): return n,log,'*** MATCH'
    return n,log,''
os.makedirs('hcout',exist_ok=True); L.sort(); print(len(L),flush=True)
with ThreadPoolExecutor(14) as ex:
    from concurrent.futures import as_completed
    for f in as_completed([ex.submit(go1,n) for _,n in L]):
        try: n,log,m=f.result(); print(m,n,log,flush=True)
        except Exception as e: print('ERR',e,flush=True)
