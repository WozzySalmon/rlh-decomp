#!/bin/bash
# post.sh NAME: tidy a landed function, check that C alone does not match when marked C++, commit, push
cd /root/projects/rlh/rlh-decomp; export RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)'
f=src/$1.c; python3 research/lead/variants/tidy.py $PWD/$f
grep -q '^#define BUILT_AS_CXX' $f && { echo -n "as C: "; RLH_AS_C=1 python3 scripts/match_check.py $f | grep -oE "(NO )?MATCH.*" | head -1 | tee /tmp/asc_$$; grep -q ^MATCH /tmp/asc_$$ && { rm /tmp/asc_$$; echo "MATCHES AS PLAIN C: take BUILT_AS_CXX out (test_match_check wants it)"; exit 1; }; rm -f /tmp/asc_$$; }
git diff --quiet -- $f || { python3 scripts/match_check.py $f | tail -1 | tee /dev/stderr | grep -q ": MATCH" || { echo "NOT A MATCH: nothing committed"; exit 1; }; git commit -qm "$1: helpers nothing calls removed (still MATCH)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" -- $f; }
git push -q; git status --short
