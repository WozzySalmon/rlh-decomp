import sys,subprocess
from tryv import *
n,tag=sys.argv[1].split(':'); r=subprocess.run([sys.executable,'scripts/adiff.py',f'{S}/{n}/{tag}/{n}.c',n],cwd=ROOT,env=ENV,capture_output=True,text=True); print(r.stdout[:int(sys.argv[2]) if len(sys.argv)>2 else 6000])
