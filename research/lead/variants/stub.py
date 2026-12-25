"""stub.py [-2] NAME...: every place (and with -2 every pair) for an empty debug macro in src/NAME.c, as C and as C++; prints what beats the file"""
import sys,re,itertools,time
from tryv import *
two='-2' in sys.argv; NS=[a for a in sys.argv[1:] if a!='-2']
K={'0':'do { } while (0);'}
def gaps(t,n):
    m=re.search(r'^[\w \*]+?\b'+re.escape(n)+r'\([^;{]*\)\s*\n\{',t,re.M); a=m.end(); b=t.index('\n}',a)
    g=[]
    for l in re.finditer(r'\n',t[a:b+1]):
        i=a+l.start(); prev=t[:i].rsplit('\n',1)[-1].split('/*')[0].rstrip()
        if re.search(r'(;|\{|\}|:|\*/)$',prev) or prev=='' : g.append(i)
    return sorted(set(g))
def words(v): 
    m=re.search(r'\((\d+) word',v); return 0 if v.startswith('MATCH') else int(m[1]) if m else 999
def go(j):
    k,t=j
    try: return k,words(one(k,t)[1])
    except Exception: return k,999
for n in NS:
    t=src(n); G=gaps(t,n); V={}
    for cx in (0,1):
        T=t if not cx else as_cxx(t)
        if cx and T==t: continue
        GG=gaps(T,n); V[(n,f'base{cx}')]=T
        subs=[(i,) for i in range(len(GG))]+([p for p in itertools.combinations(range(len(GG)),2)] if two else [])
        for s in subs:
            x=T
            for i in reversed(s): x=x[:GG[i]]+' '+K['0']+x[GG[i]:]
            V[(n,f'{cx}_'+'_'.join(map(str,s)))]=x
    s=time.time()
    with ThreadPoolExecutor(24) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    f={}
    for k,h in hs:
        if not h.startswith('ERR'): f.setdefault(h,k)
    with ThreadPoolExecutor(24) as ex: R=sorted(ex.map(go,[(k,V[k]) for k in f.values()]),key=lambda r:r[1])
    b=min(w for k,w in R if k[1].startswith('base'))
    print(n,'gaps',len(G),'variants',len(V),'distinct',len(f),'base',b,'best',[(k[1],w) for k,w in R[:4]],'%.0fs'%(time.time()-s),flush=True)
