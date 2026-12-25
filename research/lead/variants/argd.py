"""argd.py NAME[=FILE]...: the function's own parameters declared in every order that keeps the ints' and the floats' own orders"""
import sys; DA=sys.argv[1:]; sys.argv=['x']
from argo import *
def god(n,f):
    t=open(f).read(); a,F=ours(t,n); b=orig(n,mc.instruction_counts().get(F),(-99999,-99999)); B=[N(z) for z in b]; base=dist([N(z) for z in a],B)
    m=re.search(r'^([\w \*]+?\b)'+n+r'\(([^;{}]*)\)\s*\{',t,re.M); P=[re.sub(r'\s+',' ',x.strip()) for x in m[2].split(',')]
    fl=[bool(re.match(r'(const )?(float|RwReal)\b[^*]*$',x)) for x in P]; fi=[i for i,f in enumerate(fl) if f]; ii=[i for i,f in enumerate(fl) if not f]
    print(n,P); V={}
    k0=[q.start() for q in re.finditer(r'^#include .*\n',t,re.M)][0]; k1=[q.end() for q in re.finditer(r'^#include .*\n',t,re.M)][-1]
    for pos in itertools.combinations(range(len(P)),len(fi)):
        o=[]; f_=iter(fi); q=iter(ii)
        for k in range(len(P)): o.append(next(f_) if k in pos else next(q))
        body=t[k1:].replace(m[0],m[1]+n+'('+', '.join(P[k] for k in o)+')\n{',1)
        V[str(o)]=t[:k0]+f'#define {n} {n}_hdr\n'+t[k0:k1]+f'#undef {n}\n'+(m[1]+n+'('+', '.join(P[k] for k in o)+');\n')+body
    def one(kv):
        try: return dist([N(z) for z in ours(kv[1],n)[0]],B),kv[0]
        except BaseException as e: return 9999,kv[0]+' '+str(e)[:100]
    with ThreadPoolExecutor(20) as ex: R=sorted(ex.map(one,V.items()))
    print(' now',base,'|',len(V),R[:8],R[-1])
for x in DA:
    n,_,f=x.partition('='); god(n,f or f'{ROOT}/src/{n}.c')
