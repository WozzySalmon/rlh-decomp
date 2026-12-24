"""mutx.py: singles(name, text) all one-edit variants of a text; prints the distinct results near the best"""
from mut import *
from al import asweep
def singles(n,t,pre='q',top=10,cap=600):
    i,j=fnbody(t,n); V={}; seen=set()
    for tag,nb in muts(t[i:j]):
        x=t[:i]+nb+t[j:]
        if x not in seen and len(V)<cap: seen.add(x); V[n,(pre+tag)[:80]]=x
    asweep(V,top=top); return V
