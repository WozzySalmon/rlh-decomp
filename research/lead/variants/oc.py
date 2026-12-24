"""oc.climb(name, mk, start, ok, secs, seed): random moves of the statements in a list; mk(list) gives the text, ok(list) says it is legal"""
from smb import *
import random,time
def sh(k,t):
    from op import seqs,norm
    import difflib
    v,a,b=seqs(k,t); A=[norm(x) for x in a]; B=[norm(x) for x in b]
    m=sum(x.size for x in difflib.SequenceMatcher(None,A,B,False).get_matching_blocks())
    return k,max(len(A),len(B))-m,sum(x!=y for x,y in zip(a,b))/4,v
def climb(n,mk,start,ok=lambda f:True,secs=80,seed=1,batch=44,extra=('DEBUG_STUB();',),show=True,alts={},palt=.25,temp=0,hide=False):
    AL={}
    for k,v in alts.items():
        g=[k]+list(v)
        for x in g: AL[x]=g
    random.seed(seed); memo={}; sc=sh if hide else aone
    def ev(L):
        todo=[f for f in dict.fromkeys(map(tuple,L)) if f not in memo]
        with ThreadPoolExecutor(22) as ex:
            hs=list(ex.map(lambda f:cc((n,'k'+str(abs(hash(f))%10**10)),mk(list(f)))[1],todo))
            need={}
            for f,x in zip(todo,hs):
                if x in memo: memo[f]=memo[x]
                elif x.startswith('ERR'): memo[f]=(9999,x[:200])
                else: need.setdefault(x,[]).append(f)
            for (x,fs),r in zip(need.items(),ex.map(lambda q:sc((n,'k'+str(seed)+q[0][:10]),mk(list(q[1][0]))),need.items())):
                memo[x]=(r[1]+r[2],'k'+str(seed)+x[:10],r[3][:14])
                for f in fs: memo[f]=memo[x]
    cur=tuple(start); ev([cur]); best=cur; 
    if show: print('start',memo[cur])
    t0=time.time()
    while time.time()-t0<secs and memo[cur][0]:
        c=[]
        while len(c)<batch:
            f=list(cur)
            for _ in range(random.choice((1,1,2,3,4))):
                r=random.random()
                if AL and random.random()<palt:
                    c_=[i for i,x in enumerate(f) if x in AL]
                    if c_: i=random.choice(c_); f[i]=random.choice(AL[f[i]])
                    continue
                if r<.85: x=f.pop(random.randrange(len(f))); f.insert(random.randrange(len(f)+1),x)
                else:
                    e=random.choice(extra) if extra else None
                    if e and e in f and random.random()<.6: f.remove(e)
                    elif e: f.insert(random.randrange(len(f)+1),e)
            if ok(f): c.append(tuple(f))
        ev(c); m=min(c,key=lambda f:memo[f][0])
        if temp and memo[m][0]>memo[cur][0] and random.random()<2.718**(-(memo[m][0]-memo[cur][0])/temp): cur=m
        if memo[cur][0]<memo[best][0]: best=cur
        if memo[m][0]<=memo[cur][0]:
            if memo[m][0]<memo[cur][0] and show: print(memo[m],flush=True)
            cur=m
            if memo[cur][0]<memo[best][0]: best=cur
    print('BEST',memo[best],'|',' '.join(best)); return best
def hsweep(V,top=8):
    """rank by the diff with registers hidden, then words"""
    with ThreadPoolExecutor(22) as ex:
        hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
        for k,x in hs: f.setdefault(x,k)
        rs=sorted(ex.map(lambda k:sh(k,V[k]),[k for x,k in f.items() if not x.startswith('ERR')]),key=lambda r:(r[1],r[2]))
    print(len(V),'variants',len(f),'distinct',[x for x in f if x.startswith('ERR')][:1])
    for r in rs[:top]: print(r[0][1],'hidden',r[1],'words',int(r[2]*4),r[3][:40])
    return rs
