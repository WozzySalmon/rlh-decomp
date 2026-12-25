"""hs.py: score small bodies: compile helpers + one function holding BODY, find the window of the original [a,b) in it, compare shapes.
   use: from hs import *; run(V, 0x710, 0x82c, pre='...declarations...', post='...')"""
import sys; sys.argv=['x']
import ctseg,rel,os,subprocess,re,difflib
from concurrent.futures import ThreadPoolExecutor
W=open('w/cw/camera_track.c').read(); K=W.index('/* the part of camera_track shared by'); HEAD=W[:K]
O=[l.split(' ',1) for l in open('w/ct_orig.txt').read().splitlines()]
PRE='''
void camera_track(CameraActor *camera)
{
    Actor *self = &camera->actor;
    CameraWords *w = &camera->words;
    Actor *subject = camera_follow_target();
    PaddedVec look;
    PaddedVec point;
'''
def src(b,head=''): return HEAD+head+PRE+b+'\n}\n'
def asm(b,head=''):
    a,F=rel.ours(src(b,head),'camera_track'); return a
def h2(z):
    z=re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z); z=re.sub(r'\$f\d+','F',z)
    return re.sub(r'\b(?:a[0-3]|t\d|v[01]|s[0-8])\b','R',z)
ctseg.h=h2
def score(a,s,e,exact=False):
    b=[t for o,t in O if s<=int(o,16)<e]
    A=a if exact else [ctseg.h(z) for z in a]; B=b if exact else [ctseg.h(z) for z in b]
    m=difflib.SequenceMatcher(None,A,B,False).get_opcodes(); d=0
    if m and m[0][0]!='equal': m[0]=(m[0][0],m[0][2],m[0][2],m[0][3],m[0][4]) # skip what's before
    if m and m[-1][0]=='delete': m=m[:-1]
    elif m and m[-1][0]=='replace': q=m[-1]; m[-1]=(q[0],q[1],min(q[2],q[1]+q[4]-q[3]),q[3],q[4])
    for o,i1,i2,j1,j2 in m:
        if o!='equal': d+=max(i2-i1,j2-j1)
    return d
def run(V,s,e,top=15,head='',show=0):
    rel.ours(src('look.v.x=0;'),'camera_track')
    def go(kv):
        v=kv[1]; v=v if isinstance(v,tuple) else (v,head)
        try: a=asm(*v); return score(a,s,e),kv[0],a
        except BaseException as x: return 9999,kv[0]+' '+str(x)[:120],[]
    with ThreadPoolExecutor(20) as ex: R=sorted(ex.map(go,V.items()),key=lambda r:r[0])
    for d,k,a in R[:top]: print(d,k)
    for d,k,a in R[:show]:
        print('=',k)
        for i in range(0,len(a),4): print('  '.join('%-3x %-28s'%(q*4,a[q]) for q in range(i,min(i+4,len(a)))))
    return R
def show(a,s=0,e=10**6):
    for i in range(s//4,min(len(a),e//4),4): print('  '.join('%-3x %-28s'%(q*4,a[q]) for q in range(i,min(i+4,len(a),e//4))))
