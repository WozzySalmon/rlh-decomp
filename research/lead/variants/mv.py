"""mv.py: mvclimb(n, pre, stmts, post, rounds): hill-climb a run of statements: move one to another place, keep the best"""
import os
from tryv import *
from op import seqs,norm
import difflib
def score(k,t):
    v,a,b=seqs(k,t)
    if v.startswith(('MATCH','WRONG')): return (0,0)
    if not a: return (999,999)
    st=lambda x:re.sub(r'(0x[0-9a-f]+|-?\d+)$','#',x) if re.search(r'^lui|^(b|j)|^addiu \w+,\w+,-?\d{3,}$',x) else x
    m=lambda F:len(b)-sum(x.size for x in difflib.SequenceMatcher(None,[F(x) for x in a],[F(x) for x in b],False).get_matching_blocks())
    d=re.search(r'\((\d+) word',v); return (m(norm)+m(st),int(d[1]) if d else 999)
def mvclimb(n,pre,s,post,rounds=2,width=22,budget=55,cx=False):
    import time; t0=time.time()
    mk=lambda q:(as_cxx if cx else (lambda x:x))(pre+''.join(q)+post)
    best=score((n,f'mv{os.getpid()}'),mk(s)); print('start',best)
    for r in range(rounds):
        C={}
        for i in range(len(s)):
            for j in range(len(s)):
                if i==j: continue
                q=s[:i]+s[i+1:]; q=q[:j]+[s[i]]+q[j:]; C[tuple(q)]=(i,j)
        L=list(C); hs={}
        with ThreadPoolExecutor(width) as ex:
            H=list(ex.map(lambda p:cc((n,f'mv{os.getpid()}_{p[0]}'),mk(list(p[1]))),enumerate(L)))
            for (k,h),q in zip(H,L): hs.setdefault(h,(k,q))
            it=[(k,q) for h,(k,q) in hs.items() if not h.startswith('ERR')]
            R=sorted(zip(ex.map(lambda kq:score((n,kq[0][1]),mk(list(kq[1]))),it),[q for _,q in it]),key=lambda x:x[0])
        if not R or R[0][0]>=best: print('no better',best,len(it)); break
        best,s=R[0][0],list(R[0][1]); print('round',r,best,len(it),f'{time.time()-t0:.0f}s')
        if best[0]==0 or time.time()-t0>budget: break
    return best,s
def mvrand(n,pre,s,post,budget=50,width=22,seed=0,cx=False,batch=220):
    """random multi-moves (1 to 4 at once) from the best few found so far"""
    import random,time; rnd=random.Random(seed); t0=time.time()
    mk=lambda q:(as_cxx if cx else (lambda x:x))(pre+''.join(q)+post)
    pool=[(score((n,f'mr{os.getpid()}'),mk(s)),tuple(s))]; seen={tuple(s)}; objs=set()
    while time.time()-t0<budget and pool[0][0][0]>0:
        C=[]
        while len(C)<batch:
            q=list(rnd.choice(pool[:12])[1])
            for _ in range(rnd.randint(1,4)):
                x=q.pop(rnd.randrange(len(q))); q.insert(rnd.randrange(len(q)+1),x)
            if tuple(q) not in seen: seen.add(tuple(q)); C.append(tuple(q))
        with ThreadPoolExecutor(width) as ex:
            H=list(ex.map(lambda p:cc((n,f'mr{os.getpid()}_{p[0]}'),mk(list(p[1]))),enumerate(C)))
            it=[]
            for (k,h),q in zip(H,C):
                if h.startswith('ERR') or h in objs: continue
                objs.add(h); it.append((k,q))
            pool+=list(zip(ex.map(lambda kq:score((n,kq[0][1]),mk(list(kq[1]))),it),[q for _,q in it]))
        pool.sort(key=lambda x:(x[0][0]+x[0][1]/2,)); pool=pool[:40]
    print('tried',len(seen),'best',[p[0] for p in pool[:4]],f'{time.time()-t0:.0f}s')
    return pool[0]
