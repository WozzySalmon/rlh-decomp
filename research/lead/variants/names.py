"""names.py N K NAME...: does the spelling of a global's (or function's) name change NAME's words? Renames each address-named
identifier the file uses, one at a time, with K spellings, by a #define ahead of everything; prints what gets closer."""
import sys,glob,random
from tryv import *
HD='\n'.join(open(f).read() for f in glob.glob(ROOT+'/include/*.h'))
IDS=set(re.findall(r'(\w+)\s*(?:\[[^\]]*\])*\s+AT(?:_ABS)?\(0x',HD))|set(re.findall(r'(\w+)\([^;{}]*\);\s*/\* 0x',HD))
W=['main','cur','game','the','all','base','info','data','work','g','s','my','sys','tbl','ptr','val','buf','list','state','x']
def names(i,k,rnd):
    r=[]
    while len(r)<k:
        c=rnd.choice(['{w}_{i}','{i}_{w}','{i}{n}','{w}{I}'])
        r.append(c.format(w=rnd.choice(W),i=i,n=rnd.randrange(2,99),I=''.join(p.title() for p in i.split('_'))))
    return r
def score(v):
    if v.startswith('MATCH') or 'the words match' in v: return 0
    m=re.search(r'\((\d+) word',v); return int(m[1]) if m else 9999
def variants(n,k,seed=1,base=None):
    t=base or src(n); rnd=random.Random(seed); code=re.sub(r'/\*.*?\*/','',t,flags=re.S)
    use=[i for i in dict.fromkeys(re.findall(r'\w+',code)) if i in IDS and i!=n]
    j=t.index('*/')+3; V={(n,'n0'):t}
    for i in use:
        for q,nm in enumerate(names(i,k,rnd)): V[(n,f'n_{i}_{nm}')]=t[:j]+f'#define {i} {nm}\n'+t[j:]
    return V
def go(ns,k,width=20):
    V={}
    for n in ns: V.update(variants(n,k))
    with ThreadPoolExecutor(width) as ex: rs=dict(ex.map(lambda kv:(kv[0],score(one(*kv)[1])),V.items()))
    for n in ns:
        b=rs[(n,'n0')]; g=sorted((s,k[1]) for k,s in rs.items() if k[0]==n and s!=b)
        c={}
        for s,k_ in g: c.setdefault(s,k_)
        print(n,'now',b,'|',sum(1 for k in rs if k[0]==n),'tried |',[(s,x) for s,x in list(c.items())[:3]],flush=True)
if __name__=='__main__': go(sys.argv[2:],int(sys.argv[1]))
