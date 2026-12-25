"""redo.py NAME... : every saved variant (v/NAME/*/NAME.c) compiled with the SN compiler; distinct results ranked by aligned difference"""
import sys,glob,hashlib,os,time
from concurrent.futures import ThreadPoolExecutor
names=sys.argv[1:]; sys.argv=['x']
from dsw import *
def go(n,lim=None):
    t0=time.time(); T={}
    for p in glob.glob(f'v/{n}/*/{n}.c'):
        try: t=open(p,errors='replace').read()
        except OSError: continue
        T.setdefault(re.sub(r'\s+',' ',t[t.index('*/'):] if '*/' in t else t),(p.split('/')[2],t))
    V={(n,'R'+tag):t for tag,t in T.values()}
    print('==',n,len(V),'texts')
    dsweep(V,4); print('  %.0fs'%(time.time()-t0),flush=True)
if __name__=='__main__':
    for n in names: go(n)
