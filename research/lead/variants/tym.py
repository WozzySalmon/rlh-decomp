"""tym.py LO HI: retype each member access / global of near functions as an enum (its own alias set), one at a time."""
import sys
from tryv import *
from al import aone
EN='enum OwnType { OWN_TYPE_NONE = 0, OWN_TYPE_TOP = 0x80000000 };\n'
TOK=re.compile(r'(?<![\w.>&"])((?:\w+)(?:\[[^\[\]]*\])?(?:(?:->|\.)\w+(?:\[[^\[\]]*\])?)+|\b[a-z]\w*_\w+\b(?!\s*[\(\w]))')
def occ(t):
    b=t.index('{', t.index('*/')) if '*/' in t else 0
    m0=re.search(r'\n\{\n',t); b=m0.start() if m0 else b
    r=[]
    for m in TOK.finditer(t,b):
        ls=t.rfind('\n',0,m.start())+1; line=t[ls:t.find('\n',m.start())]
        if '#' in line[:1] or '/*' in t[ls:m.start()] or line.lstrip().startswith('*'): continue
        r.append((m.start(),m.end()))
    return r
def variants(n,t):
    V={}; i=t.index('*/')+3; h=t[:i]+EN+t[i:]; d=len(EN)
    for k,(a,b) in enumerate(occ(t)):
        a+=d;b+=d; e=h[a:b]; rest=h[b:b+40]
        for ty in ('enum OwnType','void *'):
            if re.match(r'\s*(=(?!=)|\|=|&=|\+=|-=|\+\+|--)',rest):
                if re.match(r'\s*=(?!=)',rest): 
                    s=h.find(';',b); rhs=h[b+rest.index('=')+1:s].strip(); x=h[:a]+f'*({ty} *)&{e} = ({ty})({rhs})'+h[s:]
                else: continue
            else: x=h[:a]+f'((__typeof__({e}))*({ty} *)&{e})'+h[b:]
            V[(n,f't{k}{"e" if ty[0]=="e" else "p"}')]=x
    return V
def main(lo,hi):
    fs=[l.split() for l in open('near20.txt')][lo:hi]; V={}
    for a,b,c,fn,f in fs:
        n=f[:-2]
        try: V.update(variants(n,src(n)))
        except Exception as e: print('skip',n,e)
    with ThreadPoolExecutor(22) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    first={}
    for k,h in hs:
        if not h.startswith('ERR'): first.setdefault((k[0],h),k)
    print(len(V),'variants',len(first),'distinct')
    def go(k): return one(k,V[k])[:2]
    with ThreadPoolExecutor(22) as ex: rs=list(ex.map(go,first.values()))
    best={}
    for k,v in rs:
        m=re.search(r'\((\d+) word',v); s=0 if v.startswith(('MATCH','WRONG')) else int(m[1]) if m else 999
        best.setdefault(k[0],[]).append((s,k[1]))
    cur={f[:-2]:int(b) for a,b,c,fn,f in fs}
    for n,l in best.items():
        l.sort(); 
        if l[0][0]<cur[n]: print(n,cur[n],'->',l[:3])
if __name__=='__main__': main(int(sys.argv[1]),int(sys.argv[2]))
