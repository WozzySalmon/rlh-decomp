"""opt2.climb(n, slots, build, secs, seed, start, groups): coordinate descent like opt.descend, plus group moves (the same
option index in every slot of a group) and random pair moves; keeps going from ties (plateau walk)."""
from opt import *
def climb(n,slots,build,secs=100,seed=0,start=None,groups=(),log=None,width=8,maxopt=400,lenpen=0):
    rnd=random.Random(seed); memo={}
    lab=[s[0] for s in slots]; N=[len(s[1]) for s in slots]; cur=list(start) if start else [0]*len(slots)
    G=[[lab.index(x) for x in g] for g in groups]; t0=time.time(); hh={}
    def ev(cs):
        todo=[c for c in dict.fromkeys(map(tuple,cs)) if c not in memo]
        with ThreadPoolExecutor(width) as ex:
            hs=list(ex.map(lambda c:cc((n,'q%d_%d'%(os.getpid(),abs(hash(c))%10**9)),build([s[1][i] for s,i in zip(slots,c)]))[1],todo)); need={}
            for c,x in zip(todo,hs):
                if x.startswith('ERR'): memo[c]=(99999,0,0,x[-160:],'')
                elif x in hh: memo[c]=hh[x]
                else: need.setdefault(x,[]).append(c)
            for (x,cl),r in zip(need.items(),ex.map(lambda q:score2((n,'D'+q[0][:12]),build([s[1][i] for s,i in zip(slots,q[1][0])])),need.items())):
                w=re.search(r'\((\d+) word',r[3]); w=int(w[1]) if w else 0; q_=re.search(r'ours (\d+) words, original (\d+)',r[3]); w+=lenpen*abs(int(q_[1])-int(q_[2])) if q_ else 0
                hh[x]=((r[0]*10+w if r[0] else 0),r[1],r[2],r[3][:60],'D'+x[:12])
                for c in cl: memo[c]=hh[x]
    ev([cur]); best=memo[tuple(cur)]; bc=cur[:]; print('start',best,flush=True); stale=0
    while time.time()-t0<secs and best[0]>0 and stale<3*len(slots):
        x=rnd.random()
        if x<.15 and G:
            g=rnd.choice(G); m=min(N[i] for i in g); cs=[]
            for k in range(m):
                c=cur[:]
                for i in g: c[i]=k
                cs.append(c)
        elif x<.6:
            i,j=rnd.sample([i for i in range(len(N)) if N[i]>1],2)
            cs=[]
            for _ in range(120):
                c=cur[:]; c[i]=rnd.randrange(N[i]); c[j]=rnd.randrange(N[j]); cs.append(c)
        else:
            i=rnd.choice([i for i in range(len(N)) if N[i]>1]); ks=range(N[i]) if N[i]<=maxopt else rnd.sample(range(N[i]),maxopt)
            cs=[cur[:i]+[k]+cur[i+1:] for k in ks]
        ev(cs); mn=min(memo[tuple(c)][0] for c in cs); b=rnd.choice([c for c in cs if memo[tuple(c)][0]==mn])
        if mn<=memo[tuple(cur)][0]:
            cur=b
        if mn<best[0]:
            best=memo[tuple(b)]; bc=b[:]; stale=0; print(round(time.time()-t0),best,flush=True)
            if log: json.dump([best,bc],open(log,'w'))
        else: stale+=1
    print('BEST',best,bc,flush=True); 
    if log: json.dump([best,bc],open(log,'w'))
    return best,bc
