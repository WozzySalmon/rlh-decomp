#!/bin/bash
# show.sh NAME...: each one's C (short header) and the original's instructions, packed
for f in "$@"; do ./d.sh $f >/dev/null; python3 - $f <<'P'
import sys,re
n=sys.argv[1]; t=open(f'/root/projects/rlh/rlh-decomp/src/{n}.c').read(); i=t.index('*/')+2
print('=====',n); print(re.sub(r'\n \* ?',' ',t[:i])[:900]); print(t[i:].strip())
P
paste -sd';' d_$f.txt | sed 's/;L/\nL/g'; done
