"""dvs.py NAME...: the current diff of each src/ file, side by side runs"""
import sys,subprocess
from concurrent.futures import ThreadPoolExecutor
from tryv import *
def g(n):
    one((n,'base'),src(n)); return subprocess.run([sys.executable,'dv.py',n,'base'],capture_output=True,text=True).stdout
with ThreadPoolExecutor(12) as ex:
    for n,o in zip(sys.argv[1:],ex.map(g,sys.argv[1:])): print('####',n); print(o)
