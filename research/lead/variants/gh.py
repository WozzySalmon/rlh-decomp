"""gh.py NAME... : every committed version of src/NAME.c against the SN compiler"""
import sys; A=sys.argv[1:]; sys.argv=['x']
from dsw import *
V={}
for n in A:
    hs=subprocess.run(['git','log','--format=%h','--',f'src/{n}.c'],cwd=ROOT,capture_output=True,text=True).stdout.split()
    for h in hs:
        t=subprocess.run(['git','show',f'{h}:src/{n}.c'],cwd=ROOT,capture_output=True,text=True).stdout
        if t: V[(n,'g'+h)]=t
for n in A: print('==',n); dsweep({k:v for k,v in V.items() if k[0]==n},4)
