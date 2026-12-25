"""uncovered.py ALL.txt: the game code that no written function covers, and which of it could still be a routine.

The function list comes from the Ghidra export, which folds some routines into the one before. So "every function has
C" says nothing about them: this looks at every word instead. ALL.txt is match_check.py's output over src/*.c; run it
from the repo's root, after status.py. It prints each stretch that holds a jump or is long. What is left on 2026-12-25
is dead words only (ends of functions no path reaches: `addiu sp`, `nop`)."""
import re,sys,glob,struct; sys.path.insert(0,'scripts')
import match_check as mc
o=mc.Original(mc.sc.ELF); ic=mc.instruction_counts()
rows=[l.split('\t') for l in open('build/status.tsv').read().split('\n')[1:] if l]
game={int(r[0],16):r for r in rows}; name={r[1]:int(r[0],16) for r in rows}
atfn={}
for f in glob.glob('include/*.h')+glob.glob('src/*.c'):
    for m in re.finditer(r'(\w+)\([^;{}]*\)\s*AT_FN\((0x[0-9a-f]+)\)',open(f).read()): atfn[int(m.group(2),16)]=m.group(1)
cov=set(); lo,hi=min(game),max(a+int(r[2]) for a,r in game.items())
for l in open(sys.argv[1]):
    m=re.search(r'^\S+: (\w+): (?:MATCH|NO MATCH) \((?:(\d+) words[;,)]|.*original (\d+))',l)
    if not m: continue
    a=name.get(m.group(1)) or next((k for k,v in atfn.items() if v==m.group(1)),None)
    if a: cov.update(range(a,a+4*int(m.group(2) or m.group(3)),4))
for a,r in game.items():
    if r[3]=='inside': cov.update(range(a,a+int(r[2]),4))
w=o.words(lo,(hi-lo)//4); runs=[]; i=0
while i<len(w):
    if lo+4*i in cov: i+=1; continue
    j=i
    while j<len(w) and lo+4*j not in cov: j+=1
    if any(w[i:j]): runs.append((lo+4*i,w[i:j]))
    i=j
jump=lambda x:x==0x03e00008 or x>>26 in(2,3) or (x>>26==0 and x&0x3f in(8,9))
print('game code',hex(lo),hex(hi),len(w),'words; covered by checked functions',len(cov),'; left',sum(len(r) for _,r in runs),'words in',len(runs),'runs')
for a,r in runs:
    if any(jump(x) for x in r) or len(r)>6: print(hex(a),len(r),'known:'+','.join(n for q,n in atfn.items() if a<=q<a+4*len(r)) or '-',' '.join('%08x'%x for x in r[:14]))
