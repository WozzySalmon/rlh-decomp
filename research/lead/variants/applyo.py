"""applyo.py FN HEADER OLD NEW: rewrite a function's parameter order in the header, its definition and every caller, then check each file"""
import sys
from porder import *
fn,h,o,n=sys.argv[1:5]; paths=[ROOT+'/include/'+h]+[ROOT+f'/src/{c}.c' for c in callers(fn)]
for p in paths:
    t=open(p).read(); u=conv(t,fn,o,n,0 if p.endswith('.h') else 1)
    if u!=t: open(p,'w').write(u)
def ck(p): r=subprocess.run([sys.executable,'scripts/match_check.py',p],cwd=ROOT,env=ENV,capture_output=True,text=True); return (r.stdout+r.stderr).strip().split('\n')[-1][:150]
with ThreadPoolExecutor(8) as ex: print('\n'.join(ex.map(ck,paths[1:])))
print('FILES','include/'+h,*[f'src/{c}.c' for c in callers(fn)])
