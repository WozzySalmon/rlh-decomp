#!/bin/bash
# check.sh: every check of the repository at once, in about a minute. Exit 1 if any fails.
#   - every file in src/ matches (match_check.py), or its comment starts with UNCHECKED; one that matches must not say so
#   - every test in scripts/tests/ passes, the whole-game build among them (test_build_game.py)
#   - research/status.md is brought up to date
# Needs RLH_DATA (the extracted disc) or RLH_ELF.
cd "$(dirname "$0")/.." || exit 1
[ -n "$RLH_DATA$RLH_ELF" ] || { echo "set RLH_DATA to the extracted disc, or RLH_ELF to SLUS_200.37" >&2; exit 2; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
ls src/*.c | awk -v t="$T" '{print > (t "/p" (NR%4))}'
for i in 0 1 2 3; do python3 scripts/match_check.py $(cat "$T/p$i") > "$T/o$i" 2>&1 & done
for t in scripts/tests/test_*.py; do
    ( python3 "$t" > "$T/$(basename "$t").log" 2>&1 || { echo "$t FAILED:"; tail -30 "$T/$(basename "$t").log"; } >> "$T/bad" ) &
done
wait
cat "$T"/o? > "$T/all"
# files with a line that isn't a match: one that could not be read while everything ran at once is tried again alone
for f in $(grep "^src" "$T/all" | grep -v ": MATCH" | grep -o "^src/[a-zA-Z0-9_]*\.c" | sort -u); do
    python3 scripts/match_check.py "$f" > "$T/one" && { echo "$f: matches alone"; echo "$f" >> "$T/good"; continue; }
    if head -1 "$f" | grep -q ": UNCHECKED ("; then echo "$f: $(grep -o "[0-9]* word(s) differ" "$T/one" | head -1) (open)"
    else { echo "$f NO LONGER MATCHES:"; head -5 "$T/one"; } >> "$T/bad"; fi
    echo "$f" >> "$T/open"
done
touch "$T/open"
for f in $(ls src/*.c | grep -vxFf <(grep -o "^src/[a-zA-Z0-9_]*\.c" "$T/all" | sort -u)); do echo "$f: no verdict" >> "$T/bad"; done
for f in $(grep -l "^/\* [a-z0-9_]* 0x[0-9a-f]*: UNCHECKED (" src/*.c | grep -vxFf "$T/open"); do echo "$f matches, but says UNCHECKED" >> "$T/bad"; done
echo "$(($(ls src/*.c | wc -l) - $(sort -u "$T/open" | wc -l))) of $(ls src/*.c | wc -l) files match"
for f in $(cat "$T/good" 2>/dev/null); do python3 scripts/match_check.py "$f" >> "$T/all"; done      # the last line of a function counts
python3 scripts/status.py --from "$T/all" | head -1
[ -s "$T/bad" ] && { cat "$T/bad"; exit 1; }
echo "everything passes, and the whole game builds as the disc's file"
