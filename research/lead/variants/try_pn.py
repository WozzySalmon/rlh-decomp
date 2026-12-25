import sys; SEED=int(sys.argv[1]) if len(sys.argv)>1 else 1; sys.argv=['x']
from argo import *
import clm
n='broken_door_make_panel'; F_=ROOT+'/research/lead/nearstart/'+n+'.c'; t=open(F_).read(); O_=orig(n,702,(-99999,-99999)); BX=[N(z) for z in O_]
i=t.index('    first_y = corner[0].y;\n'); j=t.index('    for (i = 0; i < face_total; i++) {\n        if (uvs[i].u < umin)',i)
L=[l.strip() for l in t[i:j].split('\n') if l.strip()]; NM=[l.split(' =')[0] for l in L]; print(len(L),NM)
ALT={}
for k,l in enumerate(L):
    a=[l]
    if 'step' in NM[k]:
        a+=[l.replace('/ 8.0f','* 0.125f')] if '/ 8.0f' in l else []
        b=re.sub(r'first_(u0|v0)',lambda m:'uvs[nearest[0]].'+m[1][0],l); b=re.sub(r'first_(u1|v1)',lambda m:'uvs[nearest[1]].'+m[1][0],b); b=re.sub(r'first_(x|y)',r'corner[0].\1',b); a.append(b)
    ALT[k]=a
DEP={k:[NM.index(m) for m in set(re.findall(r'first_\w+',L[k].split('=',1)[1])) if m in NM] for k in range(len(L))}
def mk(s):
    o,alt=s; return t[:i]+''.join('    '+ALT[k][alt[k]%len(ALT[k])]+'\n' for k in o)+t[j:]
def valid(s):
    p={k:q for q,k in enumerate(s[0])}
    for k in p:
        if s[1][k]%len(ALT[k])==len(ALT[k])-1 and len(ALT[k])>1: continue
        for d in DEP[k]:
            if p[d]>p[k]: return False
    return True
def sc(s):
    if not valid(s): return 9999
    try: return dist([N(z) for z in ours(mk(s),n)[0]],BX)
    except BaseException as e: return 9999
def mv(s,r):
    o,a=list(s[0]),list(s[1])
    for _ in range(20):
        O2,A2=o[:],a[:]
        x=r.random()
        if x<.75: q=r.randrange(len(O2)); v=O2.pop(q); O2.insert(max(0,min(len(O2),q+r.choice([-6,-4,-3,-2,-1,1,2,3,4,6]))),v)
        else: k=r.choice([k for k in ALT if len(ALT[k])>1]); A2[k]=r.randrange(len(ALT[k]))
        if valid((O2,A2)): return (tuple(O2),tuple(A2))
    return s
s0=(tuple(range(len(L))),(0,)*len(L)); print(sc(s0)); b=clm.go(sc,s0,mv,40,T0=1.2,seed=SEED); open('w/pn.c','w').write(mk(b[1]))
