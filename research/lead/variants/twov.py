"""twov.py NAME FILE [max]: each local (or parameter) kept in a second variable from some statement on, the later uses (all, a run of them, or one) reading that one"""
import sys; TARGS=sys.argv[1:]; sys.argv=['x']
from dsw import *
def variants(n,t,cap=6000):
    m=[m for m in re.finditer(r'^[\w][\w \*]*\b'+n+r'\([^;{]*\)\s*\{',t,re.M|re.S)][-1]; h,b=t[:m.end()],t[m.end():]; sig=m[0]
    D={}
    for q in re.finditer(r'(?:^|[;{}(,]\s*|\n\s*)((?:const |unsigned |signed |struct )*[A-Za-z_]\w*(?: (?:int|char|short|long))?)\s+(\**)(\w+)\s*(?=[=;,)])',sig[sig.index('('):]+'\n'+b):
        ty=q[1].strip()
        if ty in('return','goto','else','case','typedef','do','extern'): continue
        D.setdefault(q[3],(ty+' '+q[2]).strip())
    V={}
    for v,ty in D.items():
        U=[u.start() for u in re.finditer(r'(?<![\w.>])'+re.escape(v)+r'\b(?!\s*=[^=])(?!\s*(?:\+\+|--|[-+*/|&^]=))',b)]
        U=[u for u in U if not re.search(r'(?:'+re.escape(ty.split()[0])+r')\s*\**\s*$',b[:u]) and b[u-1]!='&']
        # insertion points: ends of statements at line ends
        S=[s.end() for s in re.finditer(r';[ \t]*(?:/\*[^\n]*\*/)?\n|\{[ \t]*\n|;(?= )',b)]
        for s in S:
            after=[u for u in U if u>=s]
            if not after: continue
            rng=[(i,j) for i in range(len(after)) for j in range(i+1,len(after)+1)]
            if len(rng)>60: rng=[(i,len(after)) for i in range(len(after))]+[(i,i+1) for i in range(len(after))]+[(0,j) for j in range(1,len(after))]
            for i,j in rng:
                x=b
                for u in reversed(after[i:j]): x=x[:u]+'second'+x[u+len(v):]
                x=x[:s]+f' second = {v};\n'+x[s:]
                V[(n,f'{v}@{s}:{i}-{j}')]=h+f'\n    {ty} second;'+x
    ks=list(V)
    if len(ks)>cap:
        import random; random.Random(1).shuffle(ks); ks=ks[:cap]
    return {k:V[k] for k in ks},len(V)
if __name__=='__main__':
    n,f=TARGS[:2]; t=open(f).read(); 
    for cx in ((0,1) if not CXX.search(t) else (1,)):
        T=as_cxx(t) if cx and not CXX.search(t) else t
        V,tot=variants(n,T,int(TARGS[2]) if len(TARGS)>2 else 6000); V[(n,'base')]=T; print('==',n,'C++' if cx else 'C',tot); dsweep(V,3)
