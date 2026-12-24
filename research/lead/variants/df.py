from op import seqs,norm
import difflib
def df(n,q,t,lo=0,hi=1<<30):
    v,a,b=seqs((n,q),t); print('=====',q,v[:60]); A=[norm(x) for x in a]; B=[norm(x) for x in b]
    for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,False).get_opcodes():
        if o!='equal' and lo<=j1*4<=hi: print(o,hex(i1*4),a[i1:i2],'|',hex(j1*4),b[j1:j2])
