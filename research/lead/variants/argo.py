"""argo.py NAME[=FILE]...: each call that mixes float and other arguments, with its arguments declared in every other order"""
import sys; A=sys.argv[1:]; sys.argv=['x']
from tryv import *
from rel import ours,orig
import match_check as mc, itertools, difflib, glob
from concurrent.futures import ThreadPoolExecutor
N=lambda z: re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z)
def dist(a,b):
    return sum(max(i2-i1,j2-j1) for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes() if o!='equal')
HD=''.join(open(f).read() for f in glob.glob(ROOT+'/include/*.h'))
PROTO={}
for m in re.finditer(r'^(?!static|typedef|#| )((?:extern )?[\w ]+?[\s\*]+)(\w+)\(([^;{}()]*)\)\s*(?:AT\w*\([^)]*\))?;',HD,re.M): PROTO.setdefault(m[2],(m[1].replace('extern',''),m[3]))
def variants(t):
    V={}
    for n in sorted(set(re.findall(r'\b(\w+)\s*\(',t))):
        if n not in PROTO: continue
        r,a=PROTO[n]; P=[x.strip() for x in a.split(',')]
        fl=[bool(re.match(r'(const )?(float|RwReal|double)\b[^*]*$',x)) for x in P]
        if not any(fl) or all(fl) or '...' in a: continue
        fi=[i for i,f in enumerate(fl) if f]; ii=[i for i,f in enumerate(fl) if not f]
        for pos in itertools.combinations(range(len(P)),len(fi)):
            o=[None]*len(P); f=iter(fi); q=iter(ii)
            for k in range(len(P)): o[k]=next(f) if k in pos else next(q)
            if o==list(range(len(P))): continue
            args=['a%d_'%k for k in range(len(P))]
            d='%s %s_o(%s) __asm__("%s");\n#define %s(%s) %s_o(%s)\n'%(r,n,', '.join(P[k] for k in o),n,n,', '.join(args),n,', '.join(args[k] for k in o))
            V[n+str(o)]=d
    return V
def go(n,f):
    t=open(f).read(); F=None
    a,F=ours(t,n); b=orig(n,mc.instruction_counts().get(F),(-99999,-99999)); B=[N(z) for z in b]; base=dist([N(z) for z in a],B)
    k=[m.end() for m in re.finditer(r'^#include .*\n',t,re.M)][-1]; V=variants(t)
    def one(kv):
        try: return dist([N(z) for z in ours(t[:k]+kv[1]+t[k:],n)[0]],B),kv[0]
        except BaseException as e: return 9999,kv[0]+' '+str(e)[:60]
    with ThreadPoolExecutor(20) as ex: R=sorted(ex.map(one,V.items()))
    print(n,'now',base,'|',len(V),'orders |',[r for r in R if r[0]<=base][:6],'fails',sum(r[0]==9999 for r in R))
if __name__=="__main__":
  for x in A:
    n,_,f=x.partition('=')
    go(n,f or f'{ROOT}/src/{n}.c')
