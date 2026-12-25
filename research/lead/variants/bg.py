import sys; sys.argv=['x']
from argo import *
import random,time
n='bfg_make_dart_gun'; t=src(n); B=[N(z) for z in orig(n,134,(-99999,-99999))]
i=t.index('    bfg_dart_record.range ='); j=t.index('\n}',i)+1; L=[l for l in t[i:j].split('\n') if l.strip()]
hd=open(ROOT+'/include/bfg.h').read()
FL=['word_01','damage','hit_type','damage2','hit_type2','falloff','range','flags','tint','word_32','lifetime']
k=[m.end() for m in re.finditer(r'^#include .*\n',t,re.M)][-1]
def mk(order,en):
    H=''.join('typedef enum { E%s_0, E%s_N = 0x7fffffff } E%s;\n'%(f,f,f) for f in en)
    out=[]
    for x in order:
        l=L[x]; m=re.match(r'\s*bfg_dart_record\.(\w+) = (.*);',l); f=m[1]
        if f in en: l='    *(E%s *)&bfg_dart_record.%s = (E%s)(%s);'%(f,f,f,m[2])
        out.append(l)
    return t[:k]+H+t[k:i]+'\n'.join(out)+'\n'+t[j:]
def sc(x):
    try: return dist([N(z) for z in ours(mk(*x),n)[0]],B)
    except BaseException as e: return 9999
b=list(range(len(L))); print(len(L),sc((b,())))
V=[(b,e) for r in range(5) for e in itertools.combinations(FL,r)]
with ThreadPoolExecutor(22) as ex: R=sorted(zip(ex.map(sc,V),[v[1] for v in V]))
print(len(V)); [print(r) for r in R[:14]]
