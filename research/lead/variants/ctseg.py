"""ctseg.py FILE [CLASS|all]: camera_track by class: how many instructions differ in shape (registers left out) and exactly"""
import sys; CA=sys.argv[1:]; sys.argv=['x']
from rel import *
from rel import _c
ST=[(0x0,'head'),(0x158,'D'),(0x290,'@'),(0x2ac,'A'),(0x5c8,'B'),(0x63c,'C'),(0xfc4,'F'),(0x185c,'E'),(0x2050,'G'),(0x20dc,'H'),(0x21b0,'I'),(0x3068,'J'),(0x323c,'tail')]
def h(z):
    z=re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z); z=re.sub(r'-?\w+\((sp|gp)\)',r'N(\1)',z)
    z=re.sub(r'^addiu (\w+),sp,\d+$',r'addiu \1,sp,N',z); z=re.sub(r'\$f\d+','F',z); return re.sub(r'\b(?:a[0-3]|t\d|v[01]|s[0-8])\b','R',z)
def seg(text,show=(),shape=True):
    a,F=ours(text,'camera_track'); b=_c.setdefault('ctb',None) or orig('camera_track',3485,(-99999,-99999)); _c['ctb']=b
    A=[h(z) for z in a] if shape else a; B=[h(z) for z in b] if shape else b
    s=difflib.SequenceMatcher(None,A,B,False); cnt={}
    for o,i1,i2,j1,j2 in s.get_opcodes():
        if o=='equal': continue
        k=bisect.bisect_right([q for q,_ in ST],j1*4)-1; c=ST[k][1]; cnt[c]=cnt.get(c,0)+max(i2-i1,j2-j1)
        if c in show or 'all' in show:
            print('--- ours %x orig %x'%(i1*4,j1*4)); [print('   -',z) for z in a[i1:i2]]; [print('   +',z) for z in b[j1:j2]]
    return cnt,len(a)
if __name__=='__main__':
    c,n=seg(open(CA[0]).read(),CA[1:]); print(n,'words; shape differences',sum(c.values()),c)
