"""blk.py FILE.c REGEX before after: the instructions round the first match in the order the allocator sees them, each pseudo with the register it got"""
import re,sys,subprocess,os
from ordx import order
def show(c,rx,a,b,nth=0):
    d='rt/blk'; os.makedirs(d,exist_ok=True); open(d+'/f.c','w').write(open(c).read())
    subprocess.run(['bash','rtlx.sh' if '#define BUILT_AS_CXX' in open(c).read() else 'rtl.sh',d+'/f.c',os.path.abspath(d),'-da'],capture_output=True)
    L=order(d+'/f.lreg'); G=open(d+'/f.greg').read(); T=open(d+'/f.lreg').read()
    D=dict((int(x),int(y)) for x,y in re.findall(r'(\d+) in (\d+)',G[G.rindex('Register dispositions'):]))
    loc={int(x):int(y) for x,y in re.findall(r';; Register (\d+) in (\d+)\.',T)}
    nm=['zero','at','v0','v1','a0','a1','a2','a3']+[f't{i}' for i in range(8)]+[f's{i}' for i in range(8)]+['t8','t9','k0','k1','gp','sp','s8','ra']
    k=[i for i,x in enumerate(L) if re.search(rx,x[2])][nth]
    f=lambda r:(nm[loc[r]] if loc[r]<32 else 'f') if r in loc else ('G'+(nm[D[r]] if D[r]<32 else 'f') if r in D else 'MEM')
    for n,x in enumerate(L[max(0,k-a):k+b]):
        s=re.sub(r'\(reg(?:/\w)*:(\w+) (\d+)\)',lambda m:f"r{m[2]}[{f(int(m[2]))}]",x[2]); s=re.sub(r' \d+ \{.*$','',s); print(n,x[1],s[:175])
if __name__=='__main__': show(sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]) if len(sys.argv)>5 else 0)
