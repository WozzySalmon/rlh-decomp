import sys,time
from dw import *
from mv import score as sc
n,f,out,b,w=sys.argv[1],sys.argv[2],sys.argv[3],float(sys.argv[4]),int(sys.argv[5]); t=src(n) if f=='-' else open(f).read()
t0=time.time(); best=sc((n,'dwc'),t)
while time.time()-t0<b:
    r,W=go(n,t,max(5,(b-(time.time()-t0))/1.6),w,show=2)
    if not r or r[0][0][0]+r[0][0][1]/2>=best[0]+best[1]/2: break
    best,t=r[0][0],W[r[0][1]]; open(out,'w').write(t)
    if best==(0,0): break
print(n,'END',best)
