"""pos.py NAME FILE: positional diff, only the words that differ (raw), when sizes agree"""
import sys
from op import seqs
def pos(n,t,out=print):
    v,a,b=seqs((n,'pos'),t); out(v[:110])
    for q,(x,y) in enumerate(zip(a,b)):
        if x!=y: out(f'{q*4:5x} {x:36}{y}')
if __name__=='__main__': pos(sys.argv[1],open(sys.argv[2]).read())
