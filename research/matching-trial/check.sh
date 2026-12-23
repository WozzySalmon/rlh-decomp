#!/bin/bash
# check.sh FILE.c [NAME] : build FILE.c the game's way and compare NAME (default: the file's base name) with the PS2 code.
# Prints each instruction (ours vs target, '!' = differs; relocated address fields are masked) and a summary line.
# Exit 0 = MATCH.
D=$(cd "$(dirname "$0")/../.." && pwd)
export RLH_ELF="${RLH_ELF:-/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)/SLUS_200.37}"
f="$1"; name="${2:-$(basename "${f%.c}")}"
addr=$(python3 -I -c 'import json,sys; s=json.load(open(sys.argv[1])); print(hex({n:a for a,n in s["functions"]}[sys.argv[2]]))' "$D/../run_like_hell_bevy/local-reference/ghidra-symbols.json" "$name") || exit 2
o="${f%.c}.o"
"$D/scripts/build.sh" "$f" "$o" || exit 2
n=$(awk -F'\t' -v a="$addr" '$1==a {print $4}' "$D/research/coverage-map.tsv")
# per-instruction view (scripts/cmp.py), then the verdict from the strict compare (mcmp.py: keeps the
# delay-slot nop and ignores the 8-byte alignment nop after a function, which cmp.py gets wrong)
python3 "$D/scripts/cmp.py" "$RLH_ELF" "$o" "$name" "$addr" --show --len "$n"
python3 "$(dirname "$0")/mcmp.py" "$o" "$name" "$addr" "$n"
