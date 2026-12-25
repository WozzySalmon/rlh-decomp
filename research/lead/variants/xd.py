"""xd.py [START END]: exact differences (registers and slots too) of the working camera_track against the original, side by side"""
import sys; A=[int(x,16) for x in sys.argv[1:3]] or [0,1<<20]; F=sys.argv[3] if len(sys.argv)>3 else 'w/cw/camera_track.c'; sys.argv=['x']
from rel import *
a,_=ours(open(F).read(),'camera_track'); b=orig('camera_track',3485,(-99999,-99999))
def n(z): return re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z)
s=difflib.SequenceMatcher(None,[n(z) for z in a],[n(z) for z in b],False); T=0
for o,i1,i2,j1,j2 in s.get_opcodes():
    if o=='equal': continue
    T+=max(i2-i1,j2-j1)
    if A[0]<=j1*4<A[1]: print('%x/%x'%(i1*4,j1*4),' ; '.join(a[i1:i2]),'  =>  ',' ; '.join(b[j1:j2]))
print(len(a),len(b),'exact differences',T)
