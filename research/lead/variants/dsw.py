"""dsw.py: dsweep(V, top): ranks variants {(name, tag): text} by the aligned difference with real addresses (own data's gp words left out)"""
from tryv import *
import rel
def ds(k,t):
    try:
        import io,contextlib
        rel.syms(); a,F=rel.ours(t,k[0]); b=rel._c.setdefault('b'+k[0],None) or rel.orig(k[0],rel.mc.instruction_counts().get(F),(-99999,-99999)); rel._c['b'+k[0]]=b
        g=lambda z:re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z)
        s=rel.difflib.SequenceMatcher(None,[g(z) for z in a],[g(z) for z in b],False)
        n=0
        for o,i1,i2,j1,j2 in s.get_opcodes():
            if o!='equal': n+=max(i2-i1,j2-j1)-sum('STR' in z for z in a[i1:i2])
        return k,n,len(a)
    except (SystemExit,IndexError,OSError) as e: return k,9999,0
def dsweep(V,top=12,width=22):
    with ThreadPoolExecutor(width) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    f={}
    for k,h in hs:
        if not h.startswith('ERR'): f.setdefault(h,k)
    er=[h for k,h in hs if h.startswith('ERR')]
    print(len(V),'variants',len(f),'distinct',len(er),'errors',er[:1])
    with ThreadPoolExecutor(width) as ex: R=sorted(ex.map(lambda k:ds(k,V[k]),f.values()),key=lambda r:r[1])
    for k,n,w in R[:top]: print(k[1],'aligned',n,'words',w)
    return R
