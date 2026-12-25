"""sx.py MODULE [TOP]: like sw.py, but counts exact differences (registers, slots) by class"""
import sys; A=sys.argv[1:]; sys.argv=['x']
import importlib
from ctseg import *
from concurrent.futures import ThreadPoolExecutor
def nx(z): return re.sub(r'STR|(?<=,)0x3f$|23104','#',re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z))
B=None
def ex(text):
    global B
    a,F=ours(text,'camera_track')
    if B is None: B=[nx(z) for z in orig('camera_track',3485,(-99999,-99999))]
    s=difflib.SequenceMatcher(None,[nx(z) for z in a],B,False); c={}
    for o,i1,i2,j1,j2 in s.get_opcodes():
        if o=='equal': continue
        k=ST[bisect.bisect_right([q for q,_ in ST],j1*4)-1][1]; c[k]=c.get(k,0)+max(i2-i1,j2-j1)
    return sum(c.values()),len(a),c
def app(m,t,v):
    if isinstance(v,str):
        i=t.index(m.S); j=t.index(m.E,i); return t[:i]+v+t[j:]
    for a,b in v:
        assert t.count(a)>=1,a[:70]; t=t.replace(a,b)
    return t
if __name__=='__main__':
    m=importlib.import_module(A[0]); t=open('w/cw/camera_track.c').read(); ex(t)
    def go(kv):
        try: return (*ex(app(m,t,kv[1])),kv[0])
        except BaseException as e: return 9999,0,str(e)[:120],kv[0]
    with ThreadPoolExecutor(20) as p: R=sorted(p.map(go,m.V.items()),key=lambda r:r[0])
    for r in R[:int(A[1]) if len(A)>1 else 12]: print(r[0],r[1],r[2],'|',r[3])
