"""tyg.py LO HI [maxbase]: greedy retyping (tym.py) with more types; keeps the best and goes on while it gets better."""
import sys,time
from tym import *
TY=['enum OwnType','void *','char *','int','unsigned int']
def variants2(n,t,tag):
    V={}
    if 'enum OwnType {' not in t: i=t.index('*/')+3; t=t[:i]+EN+t[i:]
    for k,(a,b) in enumerate(occ(t)):
        e=t[a:b]; rest=t[b:b+40]
        if 'OwnType' in t[max(0,a-60):a]: pass
        for j,ty in enumerate(TY):
            if re.match(r'\s*(=(?!=)|\|=|&=|\+=|-=|\+\+|--)',rest):
                if not re.match(r'\s*=(?!=)',rest): continue
                s=t.find(';',b); rhs=t[b+rest.index('=')+1:s].strip(); x=t[:a]+f'*({ty} *)&{e} = ({ty})({rhs})'+t[s:]
            else: x=t[:a]+f'((__typeof__({e}))*({ty} *)&{e})'+t[b:]
            V[(n,f'{tag}{k}_{j}')]=x
    return V
def score(V,n):
    with ThreadPoolExecutor(22) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    first={}
    for k,h in hs:
        if not h.startswith('ERR'): first.setdefault((k[0],h),k)
    with ThreadPoolExecutor(22) as ex: rs=list(ex.map(lambda k:one(k,V[k])[:2],first.values()))
    out={}
    for k,v in rs:
        m=re.search(r'\((\d+) word',v); s=0 if v.startswith(('MATCH','WRONG')) else int(m[1]) if m else 999
        out.setdefault(k[0],[]).append((s,k[1]))
    return {n:sorted(l) for n,l in out.items()}
def main(lo,hi,mx=6):
    fs=[l.split() for l in open('near20.txt')][lo:hi]; cur={f[:-2]:(int(b),src(f[:-2])) for a,b,c,fn,f in fs}
    live=set(cur); t0=time.time()
    for lev in range(mx):
        V={}
        for n in live:
            try: V.update(variants2(n,cur[n][1],f'g{lev}_'))
            except Exception as e: print('skip',n,str(e)[:60])
        r=score(V,None); nl=set()
        for n in live:
            if n in r and r[n][0][0]<cur[n][0]: print(lev,n,cur[n][0],'->',r[n][0]); cur[n]=(r[n][0][0],V[n,r[n][0][1]]); 
            else: continue
            if cur[n][0]: nl.add(n)
            else: print('  ***',n)
        live=nl
        if not live or time.time()-t0>70: break
if __name__=='__main__': main(int(sys.argv[1]),int(sys.argv[2]))
