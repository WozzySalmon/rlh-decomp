"""rgen.py: random search over what stands in a hole of a preprocessed file. search(cost, base statements, declarations, nops, wrappers, xs, seconds, seed)"""
import random,time,copy,re
from multiprocessing import Pool
def lists(L,acc):
    acc.append(L)
    for it in L:
        if it[0]=='w': lists(it[2],acc)
    return acc
def txt(L): return ' '.join(it[1] if it[0]=='s' else it[1][0]+' '+txt(it[2])+' '+it[1][1] for it in L)
CFG={}
def fresh(r):
    b=r.choice(CFG['bases']); return [('s',x,1) for x in b]
def mutate(g,r):
    g=copy.deepcopy(g)
    for _ in range(r.choice((1,1,1,2,2,3))):
        A=lists(g,[]); L=r.choice(A); c=r.random(); X='{ '+r.choice(CFG['xs'])+' }'
        if c<.42: L.insert(r.randrange(len(L)+1),('s',r.choice(CFG['nops']).replace('X',X),0))
        elif c<.6 and L:
            i=r.randrange(len(L)); j=r.randrange(i+1,len(L)+1); a,b=r.choice(CFG['wraps']); L[i:j]=[('w',(a.replace('X',X),b.replace('X',X)),L[i:j])]
        elif c<.82:
            K=[i for i,it in enumerate(L) if it[0]=='w' or not it[2]]
            if K:
                i=r.choice(K)
                if L[i][0]=='w': L[i:i+1]=L[i][2]
                else: L.pop(i)
        elif len(L)>1:
            i=r.randrange(len(L)-1); L[i],L[i+1]=L[i+1],L[i]
    return g
def climb(a):
    seed,t=a; r=random.Random(seed); end=time.time()+t; f=lambda g:CFG['cost'](CFG['decl']+' '+txt(g)); cur=fresh(r); cs=f(cur); best=(cs,cur); st=n=0; seen=set()
    while time.time()<end and best[0]>0:
        g=mutate(cur,r); k=txt(g)
        if k in seen or len(k)>1500: continue
        seen.add(k); s=f(g); n+=1
        if s<cs or (s==cs and len(k)<len(txt(cur))+40) or (s<cs+4 and r.random()<.04):
            st=0 if s<cs else st; cur,cs=g,s
        st+=1
        if (s,len(k))<(best[0],len(txt(best[1]))): best=(s,g)
        if st>150: cur=fresh(r); cs=f(cur); st=0
    return n,best
def search(secs,seed=1,top=6,**cfg):
    CFG.update(cfg)
    with Pool(24) as p: R=p.map(climb,[(seed*100+i,secs) for i in range(24)],1)
    print('evaluations',sum(n for n,_ in R)); out=[]; open('rgen_last.txt','w').write('\n'.join(f'{b[0]} {txt(b[1])}' for _,b in sorted(R,key=lambda z:z[1][0])))
    for s,t in sorted({(b[0],txt(b[1])) for _,b in R},key=lambda z:(z[0],len(z[1])))[:top]: print(s,t); out.append((s,t))
    return out
