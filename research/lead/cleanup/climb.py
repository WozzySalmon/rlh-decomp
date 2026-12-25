sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
import random,time
def climb(n,S,build,secs=50,seed=0,start=None,ref=None,width=20,wm=1.0):
    """S: [(label,[options])]; build(dict)->text. Coordinate descent with pair moves; prints the best"""
    f=scorer(n,ref); memo={}; r=random.Random(seed); t0=time.time(); lab=[a for a,_ in S]
    def ev(cs):
        todo=[c for c in dict.fromkeys(cs) if c not in memo]
        with ThreadPoolExecutor(width) as ex:
            for c,v in zip(todo,ex.map(lambda c:f(build({l:o[i] for (l,o),i in zip(S,c)})),todo)): memo[c]=v
    key=lambda c:(memo[c][0]+wm*memo[c][1])
    cur=tuple(start or [0]*len(S)); ev([cur]); print('start',memo[cur],flush=True); stale=0
    while time.time()-t0<secs and stale<4:
        base=key(cur); C=[]
        for i,(l,o) in enumerate(S): C+=[cur[:i]+(k,)+cur[i+1:] for k in range(len(o)) if k!=cur[i]]
        for _ in range(60):
            i,j=r.randrange(len(S)),r.randrange(len(S)); c=list(cur); c[i]=r.randrange(len(S[i][1])); c[j]=r.randrange(len(S[j][1])); C.append(tuple(c))
        ev(C); b=min(C,key=key)
        if key(b)<base: cur=b; stale=0; print(round(time.time()-t0),memo[cur],{l:i for l,i in zip(lab,cur) if i},flush=True)
        else:
            eq=[c for c in C if key(c)==base]; stale+=1
            if eq: cur=r.choice(eq)
        if memo[cur][0]==0: break
    best=min(memo,key=key); print('best',memo[best],best); return best,memo
