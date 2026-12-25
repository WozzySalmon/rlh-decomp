"""perm.py: climb(NAME, lines, build, cost): order of independent statements by moving one or two at a time"""
import random,time
from multiprocessing import Pool
def work(a):
    seed,t,L0,cost=a; r=random.Random(seed); end=time.time()+t; best=(9999,None); n=0
    while time.time()<end:
        L=L0[:]
        if seed%3: 
            for _ in range(r.choice((0,2,5,20))): i=r.randrange(len(L)); x=L.pop(i); L.insert(r.randrange(len(L)+1),x)
        c=cost(L); st=0
        while st<250 and time.time()<end:
            M=L[:]
            for _ in range(r.choice((1,1,1,2,2,3))):
                k=r.choice((1,1,2,3)); i=r.randrange(len(M)-k+1); x=M[i:i+k]; del M[i:i+k]; j=r.randrange(len(M)+1); M[j:j]=x
            d=cost(M); n+=1
            if d<c or d==c and r.random()<.5 or r.random()<.01: st=0 if d<c else st+1; L,c=M,d
            else: st+=1
            if c<best[0]: best=(c,L[:])
            if c==0: return n,best
    return n,best
def climb(L,cost,secs,seed=1):
    with Pool(24) as p: R=p.map(work,[(seed*100+i,secs,L,cost) for i in range(24)],1)
    print('evaluations',sum(n for n,_ in R)); return sorted((b for _,b in R),key=lambda b:b[0])
