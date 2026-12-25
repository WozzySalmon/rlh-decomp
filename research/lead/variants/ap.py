"""ap.py MODULE NAME...: apply the named variants of MODULE to the working camera_track"""
import sys,importlib; m=importlib.import_module(sys.argv[1]); t=open('w/cw/camera_track.c').read()
for k in sys.argv[2:]:
    for a,b in m.V[k]:
        assert a in t,(k,a[:60]); t=t.replace(a,b)
open('w/cw/camera_track.c','w').write(t)
