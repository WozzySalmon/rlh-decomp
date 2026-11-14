"""names_check.py [ROOT]: one name per address and one prototype per function (the lead's step 3 after each round;
2026-11-08). Prints, one line each:

- an address with more than one name, from the headers' AT/AT_ABS, the Ghidra export's data names and the files'
  OWN (Ghidra's own labels, PTR_/s_/DAT_..., are not counted: a real name over one is the point);
- a function with more than one prototype in include/ (round 5's voice_line_alive and round 6's
  mem_layers_reset_for_level had two, with different parameter types, and every file including both broke);
- "stop: NAME has AT twice: ...", a global declared twice; then nothing else is checked.

Exit status 1 when it prints anything. ROOT defaults to this checkout (a second worktree compares a base).

    RLH_DATA=... RLH_PORT=... python3 research/matching-run/names_check.py
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
os.chdir(ROOT)
import swap_check as sc  # noqa: E402

GHIDRA_LABEL = re.compile(r"^(PTR_|s_|u_|DAT_|LAB_|FUN_|switchD|caseD|PTR_s_)")
PROTOTYPE = re.compile(r"^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(([^;{}]*)\)\s*(?:AT\([^)]*\)\s*)?(?:__attribute__\(\([^;]*\)\)\s*)?;", re.M)
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "typeof", "__attribute__", "AT", "AT_ABS", "OWN"}


def strip_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: " " * len(m.group(0)) if "\n" not in m.group(0) else "\n" * m.group(0).count("\n"), text, flags=re.S)


def addresses():
    names = collections.defaultdict(set)
    for n, a in sc.header_addresses(os.path.join(ROOT, "include")).items():
        names[a].add(n)
    for n, a in sc.Symbols(include=os.path.join(ROOT, "include")).data.items():
        names[a].add(n)
    for f in glob.glob(os.path.join(ROOT, "src", "*.c")):
        for n, a in sc.own_addresses(f).items():
            names[a].add(n)
    return {a: sorted(n for n in ns if not GHIDRA_LABEL.match(n)) for a, ns in names.items()}


def prototypes():
    seen = collections.defaultdict(list)
    for h in sorted(glob.glob(os.path.join(ROOT, "include", "*.h"))):
        text = strip_comments(open(h, encoding="latin-1").read())
        for m in PROTOTYPE.finditer(text):
            line = m.group(0)
            if line.lstrip().startswith(("typedef", "extern", "#", "return")) or m.group(1) in KEYWORDS or "(*" in line:
                continue
            seen[m.group(1)].append((os.path.basename(h), text.count("\n", 0, m.start()) + 1, " ".join(line.split())))
    return {n: places for n, places in seen.items() if len(places) > 1}


def main():
    bad = 0
    try:
        found = addresses()
    except SystemExit as stop:  # swap_check's "NAME has AT twice: ...", a global declared twice (2026-11-13)
        print(f"stop: {stop}")
        return 1
    for a, ns in sorted(found.items()):
        if len(ns) > 1:
            bad += 1
            print(f"address {a:#x}: {' '.join(ns)}")
    for n, places in sorted(prototypes().items()):
        bad += 1
        print(f"function {n}: " + "; ".join(f"{h}:{line} {decl}" for h, line, decl in places))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
