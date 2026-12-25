"""pdiff.py NAME OUTPUT: what a permuter try changed, token by token"""
import re,difflib,sys
n,o=sys.argv[1:3]; B='/root/projects/rlh/rlh-decomp/build/permuter/'+n+'/'
def norm(p):
    s=re.sub(r'/\*.*?\*/','',open(p).read(),flags=re.S); s=s[[m.start() for m in re.finditer(r'\b'+n+r'\(',s)][-1]:]
    return [str(int(t,0)) if re.match(r'^0x[0-9a-fA-F]+$',t) else t for t in re.findall(r'"[^"]*"|\w+|[^\w\s]',s)]
a,b=norm(B+'base.c'),norm(B+o+'/source.c')
for op,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
    if op!='equal' and not set(b[j1:j2]+a[i1:i2])<=set('(){}'): print(' '.join(a[max(0,i1-8):i1]),'[',' '.join(a[i1:i2]),'] -> [',' '.join(b[j1:j2]),']',' '.join(b[j2:j2+6]))
