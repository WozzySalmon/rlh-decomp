#!/bin/bash
# allsrc.sh: every src file that says MATCH must still match; prints those that don't
cd /root/projects/rlh/rlh-decomp; export RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'
grep -l "match_check.py: MATCH" src/*.c | xargs -P 20 -n 12 python3 scripts/match_check.py -j 1 2>&1 | grep -v ": MATCH" | grep "^src" ; echo done
