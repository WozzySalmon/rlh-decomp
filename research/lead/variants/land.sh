#!/bin/bash
# land.sh "MESSAGE" FILE...: full match check and every test side by side, then status, commit, push. Stops at the first failure
cd /root/projects/rlh/rlh-decomp; export RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'; M="$1"; shift
timeout 110 python3 scripts/match_check.py -j 16 src/*.c > /tmp/all.txt & p=$!
f=/tmp/land_$$; for t in scripts/tests/test_*.py; do ( timeout 110 python3 $t >/tmp/t_$(basename $t).log 2>&1 || echo "$t FAILED" >> $f ) & done; wait
tail -1 /tmp/all.txt; [ -e $f ] && { cat $f; rm $f; exit 1; }
want=$(python3 scripts/status.py | tee /dev/stderr | grep -c proven); grep -v ": MATCH" /tmp/all.txt | cut -d: -f2 | tr '\n' ' '; echo
git commit -qm "$M

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" -- "$@" research/status.md && git push -q; git status -sb
