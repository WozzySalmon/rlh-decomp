import sys
U=sys.argv[1:]; sys.argv=['x']
from rel import *
from sr1 import O
ST=[(a,c[0]) for a,c in O]; NW=2319
def pc(t,show=(),exact=False): return percase(t,'script_run_actions',ST,show,NW,exact)
def try_(d,top=20,keys=()):
    def go(kv):
        try: return kv[0],pc(kv[1])
        except SystemExit as e: return kv[0],({'ERR '+str(e)[-90:]:9999},0)
    syms()
    with ThreadPoolExecutor(20) as ex: res=list(ex.map(go,d.items()))
    for k,(c,n) in sorted(res,key=lambda z:sum(z[1][0].values()))[:top]: print(k,'words',n,'off',sum(c.values()),'cases',len(c),{q:c.get(q,0) for q in keys} if sum(c.values())<9999 else c)
def rp(x,*p):
    for a,b in p: assert x.count(a)==1,(x.count(a),a[:70]); x=x.replace(a,b)
    return x
if __name__=='__main__':
    c,n=pc(open('SR.c').read(),[int(z) if z.isdigit() else z for z in U]); print(n,sum(c.values()),'cases',len(c)); print(sorted(c.items(),key=lambda z:-z[1]))
