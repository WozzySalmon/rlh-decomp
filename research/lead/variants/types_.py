"""types_.py [-p] NAME...: is a field's or a global's type wrong? Reads and writes each field / global of the function through
another type (an enum, a pointer, a one-int struct), everywhere it is used at once and one use at a time; -p: pairs of the
ones that change the code. Prints what gets closer."""
import sys,itertools
from names import IDS,score,HD
from tryv import *
PRE='enum ZE { ZE0, ZE1 }; struct ZS { int v; }; struct ZF { float v; }; union ZU { int v; float f; };\n'
WR={'e':'(*(enum ZE *)&%s)','p':'(*(int *)(void **)&%s)','s':'(((struct ZS *)&%s)->v)','f':'(((struct ZF *)&%s)->v)','u':'(((union ZU *)&%s)->v)','i':'(*(int *)&%s)','w':'(*(unsigned int *)&%s)','F':'(*(float *)&%s)'}
del WR['p']
EX=re.compile(r'(?<![\w.>&*])(?:\w+(?:\[[^\[\]]*\])?)(?:(?:->|\.)\w+(?:\[[^\[\]]*\])?)+(?![\w(\[.]|->|\s*\()|(?<![\w.>&"])([a-z]\w*)(?![\w(\[.]|->|\s*\()')
def body(t,n):
    m=[x for x in re.finditer(r'^[\w \*]*\b%s\([^;{]*\)\s*\{'%n,t,re.M)]; return m[-1].end()
def sites(t,n):
    b=body(t,n); com=[(m.start(),m.end()) for m in re.finditer(r'/\*.*?\*/|"[^"\n]*"',t,re.S)]; r=[]
    for m in EX.finditer(t,b):
        if any(a<=m.start()<c for a,c in com): continue
        e=m[0]
        if m[1] and e not in IDS: continue
        if m[1] is None and not re.search(r'->|\.[a-z]',e): continue
        if re.match(r'\d',e): continue
        r.append((m.start(),m.end(),e))
    return r
def fld(e): return re.sub(r'\[[^\]]*\]$','',re.split(r'->|\.',e)[-1])
def apply_(t,n,ch):
    """ch: [(start,end,wrapper)]"""
    for a,b,w in sorted(ch,reverse=True): t=t[:a]+WR[w]%t[a:b]+t[b:]
    k=re.search(r'^[\w \*]*\b%s\([^;{]*\)\s*\{'%n,t,re.M).start()
    # the types go ahead of the first function of the file that is not a prototype
    k=min([m.start() for m in re.finditer(r'^(?:static|void|int|float|unsigned|char|[A-Z]\w+)[\w \*]*\([^;{]*\)\s*\{',t,re.M)]+[k]); return t[:k]+PRE+t[k:]
def groups(t,n):
    S=sites(t,n); G={}
    for a,b,e in S: G.setdefault('F:'+fld(e),[]).append((a,b)); 
    if len(S)<=60:
        for q,(a,b,e) in enumerate(S):
            if len(G['F:'+fld(e)])>1: G[f'{q}:{e}']=[(a,b)]
    return G
def run_(V,width=20):
    with ThreadPoolExecutor(width) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
    for k,h in hs:
        if not h.startswith('ERR'): f.setdefault((k[0],h),k)
    with ThreadPoolExecutor(width) as ex: return dict(ex.map(lambda k:(k,score(one(k,V[k])[1])),f.values()))
def singles(n,base=None,ws='esfuiwF'):
    t=base or src(n); G=groups(t,n); V={(n,'t0'):t}; M={}
    for i,(g,ps) in enumerate(G.items()):
        for w in ws: V[(n,f't{i}{w}')]=apply_(t,n,[(a,b,w) for a,b in ps]); M[f't{i}{w}']=(g,ps,w)
    return V,M
def go(ns,pairs=False):
    AV={}; MM={}
    for n in ns:
        try: V,M=singles(n)
        except Exception as e: print(n,'skipped',repr(e)[:80]); continue
        AV.update(V); MM[n]=M
    R=run_(AV)
    for n in MM:
        r={k[1]:s for k,s in R.items() if k[0]==n}; b=r.get('t0'); g=sorted((s,k) for k,s in r.items() if k!='t0')
        print(n,'now',b,'|',len(g),'distinct |',[(s,MM[n][k][0],MM[n][k][2]) for s,k in g if s<=b][:5],flush=True)
        if pairs and b:
            t=src(n); top=[k for s,k in g if s<b+25][:22]; V={(n,'t0'):t}
            for x,y in itertools.combinations(top,2):
                px,py=MM[n][x],MM[n][y]
                if set(px[1])&set(py[1]): continue
                V[(n,x+y)]=apply_(t,n,[(a,b_,px[2]) for a,b_ in px[1]]+[(a,b_,py[2]) for a,b_ in py[1]])
            q=sorted((s,k[1]) for k,s in run_(V).items())[:3]
            print('   pairs',len(V),[(s,[MM[n][z][0]+':'+MM[n][z][2] for z in re.findall(r't\d+\w',k)]) for s,k in q if k!='t0'],flush=True)
if __name__=='__main__':
    a=sys.argv[1:]; p='-p' in a; go([x for x in a if x!='-p'],p)
