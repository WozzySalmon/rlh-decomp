sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
from tv import _m
def side(n,t,ctx=2,ref=None):
    a=keep(asm(t)); b=keep(asm(ref or src(n)))
    for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
        if o=='equal': print('   ...',a[max(i1,i2-ctx):i2]); continue
        for k in range(max(i2-i1,j2-j1)): print('! %-34s| %s'%(a[i1+k] if i1+k<i2 else '',b[j1+k] if j1+k<j2 else ''))
if __name__=='__main__': side(sys.argv[1],open(sys.argv[2]).read())
