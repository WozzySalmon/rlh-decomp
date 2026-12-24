"""prio.py DUMPDIR/BASE: every global pseudo by the allocator's priority: refs, live length, the register it got"""
import re,sys,math
b=sys.argv[1]; l=open(b+'.lreg').read(); g=open(b+'.greg').read()
R={int(m[1]):(int(m[2]),int(m[3]),m[0][:110].replace('\n',' ')) for m in re.finditer(r'Register (\d+) used (\d+) times across (\d+) insns[^\n]*',l)}
d=dict((int(a),int(c)) for a,c in re.findall(r'(\d+) in (\d+)',g[g.rindex('Register dispositions'):]))
al=re.search(r';; \d+ regs to allocate:([^\n]*)',g); al=[int(x) for x in re.findall(r'(\d+)(?: \(\d+\))?',re.sub(r'\([^)]*\)','',al[1]))] if al else []
nm=lambda h:(['zero','at','v0','v1','a0','a1','a2','a3']+[f't{i}' for i in range(8)]+[f's{i}' for i in range(8)]+['t8','t9','k0','k1','gp','sp','s8','ra'])[h] if h is not None and h<32 else h
use={}
for r in al:
    if r in R:
        n,len_,t=R[r]; print(f'{r:4} {nm(d.get(r))!s:5} refs {n:3} len {len_:4} pri {int(math.log2(n))*n/len_ if n>1 else 0:.4f}')
