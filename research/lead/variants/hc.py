"""hc.py: climbtext(N, text, rounds): greedy small edits (mut.muts + mut2.muts2) from a given text; prints each step"""
from mut2 import *
def variants(N,t,cap=900):
    i,j=fnbody(t,N); V={}
    for tag,nb in list(muts(t[i:j]))+list(muts2(t[i:j])):
        V.setdefault(t[:i]+nb+t[j:],(N,('h'+tag)[:70]))
    return {k:x for x,k in list(V.items())[:cap]}
def climbtext(N,t,rounds=3,width=20,cap=900):
    b=aone((N,'hcb'),t); best=(b[1]+b[2],b[2]); print('base',b[1:3],flush=True)
    for r in range(rounds):
        V=variants(N,t,cap)
        with ThreadPoolExecutor(width) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
        f={}
        for k,h in hs:
            if not h.startswith('ERR'): f.setdefault(h,k)
        with ThreadPoolExecutor(width) as ex: rs=sorted(ex.map(lambda k:aone(k,V[k]),f.values()),key=lambda x:(x[1]+x[2],x[2]))
        print('round',r,len(V),'variants',len(f),'distinct',[(x[0][1],x[1],x[2]) for x in rs[:5]],flush=True)
        if not rs or (rs[0][1]+rs[0][2],rs[0][2])>=best: break
        best=(rs[0][1]+rs[0][2],rs[0][2]); t=V[rs[0][0]]; open(f'hc_{N}.c','w').write(t)
        if rs[0][3].startswith('MATCH'): print('*** MATCH'); break
    return t
if __name__=='__main__':
    n,tag=sys.argv[1].split(':'); climbtext(n,open(f'{S}/{n}/{tag}/{n}.c').read(),int(sys.argv[2]) if len(sys.argv)>2 else 3)
