"""clm.py: anneal over statement order and enum fields. go(build, state0, moves, score, secs)"""
import random,time,math
from concurrent.futures import ThreadPoolExecutor
def go(sc,s0,move,secs=50,chains=22,T0=1.5,seed=1):
    end=time.time()+secs; best=[(sc(s0),s0)]; seen={}
    def chain(c):
        rng=random.Random(seed*1000+c); s=s0; d=best[0][0]; n=0
        while time.time()<end and best[0][0]>0:
            T=T0*max(0.05,(end-time.time())/secs); q=move(s,rng); k=repr(q)
            e=seen.get(k)
            if e is None: e=seen[k]=sc(q); n+=1
            if e<=d or rng.random()<math.exp((d-e)/T): s,d=q,e
            if e<best[0][0]: best.insert(0,(e,q)); print('%5.1fs'%(secs-(end-time.time())),e,q,flush=True)
            elif c%3==0 and d>best[0][0]+6: s,d=best[0][1],best[0][0]
        return n
    with ThreadPoolExecutor(chains) as ex: n=sum(ex.map(chain,range(chains)))
    print(n,'tries; best',best[0]); return best[0]
