"""win.py DUMPBASE PASS REGEX [before after which]"""
import sys
from bbd import *
b,p,rx=sys.argv[1:4]; B,A,W=(int(z) for z in (sys.argv[4:7]+['20','30','0'][len(sys.argv)-4:]))
I=insns(open(f'{b}.{p}').read()); h=[i for i,x in enumerate(I) if re.match(r'\((insn|jump_insn|call_insn)',x) and re.search(rx,x)][W]
for x in I[max(0,h-B):h+A]:
    if x.startswith('(note') and not re.search('LOOP|BASIC',x): continue
    s=short(x)
    if s: print(s[:130])
