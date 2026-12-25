#!/bin/bash
# check.sh: every file and every test at once. A file that doesn't match must say UNCHECKED in its comment; one that could not be read is tried again alone
cd /root/projects/rlh/rlh-decomp; export RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'; bad=/tmp/bad_$$; : >$bad
T=$(mktemp -d); ls src/*.c | awk -v t=$T '{print > (t "/p" (NR%4))}'
for i in 0 1 2 3; do timeout 110 python3 scripts/match_check.py $(cat $T/p$i) > $T/o$i 2>&1 & done; for t in scripts/tests/test_*.py; do ( timeout 110 python3 $t >/tmp/t_$(basename $t).log 2>&1 || echo "$t FAILED" >> $bad ) & done; wait; cat $T/o? > /tmp/all.txt; rm -r $T
for f in $(grep -v ": MATCH" /tmp/all.txt | grep -o "^src/[a-zA-Z0-9_]*\.c" | sort -u); do python3 scripts/match_check.py $f | grep -q ": MATCH" && { echo "$f: read error, matches alone"; continue; }; if head -30 $f | grep -q UNCHECKED; then echo "$f: open"; else echo "$f NO LONGER MATCHES" >> $bad; fi; done
for f in $(ls src/*.c | grep -vxFf <(grep -o "^src/[a-zA-Z0-9_]*\.c" /tmp/all.txt | sort -u)); do echo "$f: NO VERDICT (the check was cut off?)" >> $bad; done
grep ": MATCH" /tmp/all.txt | cut -d: -f1 | sort -u | grep -vxFf <(grep "^src" /tmp/all.txt | grep -v ": MATCH" | cut -d: -f1 | sort -u) | wc -l | sed "s/$/ of $(ls src/*.c | wc -l) files match/"; [ -s $bad ] && { cat $bad; rm $bad; exit 1; }; rm $bad; python3 scripts/status.py | head -1
