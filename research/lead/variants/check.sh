#!/bin/bash
# check.sh: every file and every test at once. A file that doesn't match must say UNCHECKED in its comment; one that could not be read is tried again alone
cd /root/projects/rlh/rlh-decomp; export RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'; bad=/tmp/bad_$$; : >$bad
timeout 110 python3 scripts/match_check.py -j 16 src/*.c > /tmp/all.txt & for t in scripts/tests/test_*.py; do ( timeout 110 python3 $t >/tmp/t_$(basename $t).log 2>&1 || echo "$t FAILED" >> $bad ) & done; wait
for f in $(grep -v ": MATCH" /tmp/all.txt | grep -o "^src/[a-zA-Z0-9_]*\.c" | sort -u); do python3 scripts/match_check.py $f | grep -q ": MATCH" && { echo "$f: read error, matches alone"; continue; }; if head -30 $f | grep -q UNCHECKED; then echo "$f: open"; else echo "$f NO LONGER MATCHES" >> $bad; fi; done
tail -1 /tmp/all.txt; [ -s $bad ] && { cat $bad; rm $bad; exit 1; }; rm $bad; python3 scripts/status.py | head -1
