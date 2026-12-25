"""sw.py MODULE [CLASS...]: try each text of MODULE.V (dict name -> text or list of (old,new)) at MODULE.S..MODULE.E in the working camera_track; print shape differences by class"""
import sys; A=sys.argv[1:]; sys.argv=['x']
import ctseg,importlib
from concurrent.futures import ThreadPoolExecutor
m=importlib.import_module(A[0]); t=open('w/cw/camera_track.c').read()
def app(v):
    if isinstance(v,str):
        i=t.index(m.S); j=t.index(m.E,i); return t[:i]+v+t[j:]
    u=t
    for a,b in v:
        assert u.count(a)>=1,a[:60]; u=u.replace(a,b)
    return u
def go(kv):
    try: c,n=ctseg.seg(app(kv[1])); return kv[0],n,c
    except BaseException as e: return kv[0],0,{'fail':str(e)[:150]}
ctseg.seg(t)
with ThreadPoolExecutor(20) as ex:
    R=list(ex.map(go,m.V.items()))
for k,n,c in sorted(R,key=lambda r:sum(v for v in r[2].values() if isinstance(v,int)) if 'fail' not in r[2] else 1e9): print('%-26s'%k,n,{q:v for q,v in c.items() if not A[1:] or q in A[1:] or q=='fail'})
