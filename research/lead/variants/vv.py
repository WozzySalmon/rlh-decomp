"""vv.py MODULE NAME CLASS...: write variant NAME of MODULE to w/vv/camera_track.c and show its differences"""
import sys; A=sys.argv[1:]; sys.argv=['x']
import importlib,os
m=importlib.import_module(A[0]); t=open('w/cw/camera_track.c').read(); v=m.V[A[1]]
if isinstance(v,str): i=t.index(m.S); j=t.index(m.E,i); t=t[:i]+v+t[j:]
else:
    for a,b in v: t=t.replace(a,b)
os.makedirs('w/vv',exist_ok=True); open('w/vv/camera_track.c','w').write(t)
