#!/bin/bash
# triage.sh BATCH: what a stopped helper left in its tree (2026-11-15, the OpenCode limit)
cd /root/projects/rlh-decomp
export RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/run_like_hell_bevy
T=build/trees/$1
git -C $T status --short
python3 research/matching-run/gate.py batch $1
for f in $(git -C $T status --short | awk '/ src\/.*\.c$/{print $2}'); do (cd $T && python3 scripts/match_check.py $f 2>&1 | tail -1; head -1 $f); done
