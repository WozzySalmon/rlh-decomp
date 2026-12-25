"""rets.py NAME FILE: each function it calls declared as returning nothing, or something, one at a time and in pairs"""
import sys; RARGS=sys.argv[1:]; sys.argv=['x']
from boolsw import *
import itertools
def rv(n,t):
    h,b=split(n,t); W=set(re.findall(r'\b([A-Za-z_]\w*)\s*\(',b)); out=[]
    for m in re.finditer(r'^((?:extern |static |__inline__ )*)((?:const )?(?:struct |unsigned )?\w+(?: \w+)??)( \**|\*+ ?)(\w+)\(([^;{}]*)\)\s*(?:__attribute__[^;]*)?;',t,re.M):
        if m[4] not in W or m[4]==n: continue
        void=m[2]=='void' and '*' not in m[3]
        a,e=m.start(2),m.end(3); used=re.search(r'(?:[=(,!&|?:<>+\-*/]|return)\s*(?:\([^()]*\)\s*)?'+m[4]+r'\s*\(',b)
        if void: out.append((a,e,m[4],'int ')); 
        elif not used or re.search(r'[;{})]\s*'+m[4]+r'\s*\(',b): out.append((a,e,m[4],'void ')) if not used else None
    return out
if __name__=='__main__':
    n,f=RARGS[:2]
    for cx in (0,1):
        try: t=prep(n,open(f).read(),bool(cx))
        except Exception as e: print(n,'prep',e); continue
        V={(n,'base'):t}; C=rv(n,t)
        for a,e,name,ty in C: V[(n,f'{name}->{ty.strip()}')]=t[:a]+ty+t[e:]
        if len(C)<=26:
            for (a,e,m1,t1),(a2,e2,m2,t2) in itertools.combinations(C,2):
                p,q=((a,e,t1),(a2,e2,t2)) if a>a2 else ((a2,e2,t2),(a,e,t1)); x=t[:p[0]]+p[2]+t[p[1]:]; x=x[:q[0]]+q[2]+x[q[1]:]; V[(n,f'{m1}+{m2}')]=x
        print('==',n,'C++' if cx else 'C',len(C)); dsweep(V,3)
