"""regn.py: region(V,k,n,lo,hi): differences inside one stretch of the original only"""
import rel
def region(V,k,n,lo,hi):
    a,F=rel.ours(V[k],n); b=rel.orig(n,rel.mc.instruction_counts().get(F),(-99999,-99999))
    s=rel.difflib.SequenceMatcher(None,a,b,False); c=0
    for o,i1,i2,j1,j2 in s.get_opcodes():
        if o!='equal': c+=sum(1 for j in range(j1,max(j2,j1+1)) if lo<=j*4<hi)
    return c
