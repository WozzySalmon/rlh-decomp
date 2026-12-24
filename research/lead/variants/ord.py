"""ord.py: loads' and stores' offsets in a word range, for each distinct variant"""
from tryv import *
from op import seqs
def orders(V,lo,hi,width=18,only=None):
    with ThreadPoolExecutor(width) as ex:
        hs=list(ex.map(lambda kv:cc(*kv),V.items())); f={}
        for k,h in hs: f.setdefault(h,[]).append(k[1])
        def go(h):
            k=(list(V)[0][0],f[h][0]); v,a,b=seqs(k,V[k]); return v,a,b,f[h]
        R=list(ex.map(go,[h for h in f if not h.startswith('ERR')]))
    def s(x): return [q.split()[0]+' '+q.split(',')[1].split('(')[0] for q in x[lo//4:hi//4] if q[0]=='l' and '(' in q]
    for v,a,b,ks in sorted(R,key=lambda r:int((re.search(r'\((\d+) word',r[0]) or [0,0])[1])): print(v[:24],ks[:7],len(ks),s(a))
    print('orig',s(b))
if __name__=='__main__':
    import io,contextlib,sys
    with contextlib.redirect_stdout(io.StringIO()): m=__import__(sys.argv[1])
    orders(m.V,int(sys.argv[2],16),int(sys.argv[3],16))
