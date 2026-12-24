"""L2.py NAME TAG WAS "why" "words the description starts with" ["words it ends before"]: set src's header to just that description, land the variant, tidy, commit, push"""
import sys,subprocess,re
from tryv import *
N,tag,was,why,start=sys.argv[1:6]; end=sys.argv[6] if len(sys.argv)>6 else None
p=f'{ROOT}/src/{N}.c'; t=open(p).read(); j=t.index('*/'); h=re.sub(r'\n \* ?',' ',t[:j]).rstrip(); 
r=one((N,tag),open(f'{S}/{N}/{tag}/{N}.c').read())[1]; print(r); assert r.startswith('MATCH')
i=h.index(start); d=h[i:]; d=d[:d.index(end)].rstrip() if end else d
a=re.match(r'/\* (\w+ 0x\w+)',h)[1]
open(p,'w').write(f'/* {a}: {d} */'+t[j+2:])
o=subprocess.run([sys.executable,'done.py',N,tag,was,why],capture_output=True,text=True); print((o.stdout+o.stderr).strip().split('\n')[-1])
if o.returncode: subprocess.run(['git','-C',ROOT,'checkout','--',f'src/{N}.c']); sys.exit('NOT LANDED, src put back')
print(subprocess.run(['./post.sh',N],capture_output=True,text=True).stdout)
