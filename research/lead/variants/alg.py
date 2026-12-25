"""alg.py NAME FILE: how much of the original is missing once shifted code is lined up: with registers hidden, and with them"""
import sys; from tryv import *
from op import seqs,norm
import difflib
for n in sys.argv[1:]:
    p=n if '/' in n else f'{ROOT}/src/{n}.c'; k=os.path.basename(p)[:-2]
    v,a,b=seqs((k,'alg'),open(p).read())
    m=lambda F:len(b)-sum(x.size for x in difflib.SequenceMatcher(None,[F(x) for x in a],[F(x) for x in b],False).get_matching_blocks())
    print(k,len(a),len(b),'shape',m(norm),'exact',m(lambda x:x),v[:60])
