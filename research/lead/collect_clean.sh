#!/bin/bash
# collect_clean.sh NAME "MESSAGE" [MODEL]: collect a clean-up batch, gate it, commit and push (2026-11-16)
cd /root/projects/rlh-decomp
export RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/run_like_hell_bevy GATE_MODEL="${3:-DeepSeek V4.1 Flash}"
python3 research/matching-run/gate.py collect $1 2>&1 | grep -v '^next'
python3 research/matching-run/gate.py check --commit --lead "$2" 2>&1 | tail -3
s=${PIPESTATUS[0]}
[ $s -eq 0 ] && git push -q && git status -sb | head -1
exit $s
