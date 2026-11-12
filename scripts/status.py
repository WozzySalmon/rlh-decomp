"""status.py [--check]: where every game function stands, from the tree as it is.

Writes research/status.md (the counts and the work lists; committed) and build/status.tsv (a row per function; not
committed). --check writes nothing and says whether research/status.md is the tree's (exit 1 when it isn't).

A function's state comes from two things the repository already has: match_check.py over every file in src/
(about 40 s), and the coverage map (research/coverage-map.tsv: what the replays ran of the original's function).

    match        its C compiles to the original's words, every address right: every path is proven
    replays-all  no match, but the replays run every instruction of it and every branch both ways (swap_check.py
                 found it SAME): every path is proven
    replays-part SAME on the paths the replays reach; part of it never runs, so that part is unproven
    unchecked    written, and no check holds: its first line says UNCHECKED (no match, and the replays don't reach
                 it), or it has no verdict and the replays never reach it
    inside       no file of its own, on purpose: research/status-notes.tsv says where it is and why (a jump-table
                 case the export lists as a function, which is in its owner's file; a fragment or crt0, not C)
    missing      not written

A file with no verdict on its first line is one written for the replays; every one of those the replays reach
was SAME when it was written and at every full check since (research/helpers.md). This script doesn't run the
replays: it trusts that, and the map's age is its own (said in the output).
"""
import collections
import csv
import glob
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import verdict  # noqa: E402

MAP = os.path.join(ROOT, "research", "coverage-map.tsv")
MAP_NOTES = os.path.join(ROOT, "research", "coverage-map.md")
NOTES = os.path.join(ROOT, "research", "status-notes.tsv")
OUT_MD = os.path.join(ROOT, "research", "status.md")
OUT_TSV = os.path.join(ROOT, "build", "status.tsv")
RESULT = re.compile(r"^(src/\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS)(?: \((\d+) word)?")
STATES = ["match", "replays-all", "replays-part", "unchecked", "inside", "missing"]
SAYS = {
    "match": "Matches the original byte for byte",
    "replays-all": "No match, but the replays run every instruction and every branch both ways",
    "replays-part": "Same on the paths the replays reach; part of it never runs",
    "unchecked": "Written, no check holds (no match, and the replays don't reach it)",
    "inside": "No file of its own, on purpose: a jump-table case in its owner's file, or not C (`status-notes.tsv`)",
    "missing": "Not written",
}
PROVEN = ("match", "replays-all")
NEAR = 20        # "close to a match": this many differing words or fewer
LIST = 20        # rows of a work list



NUDGE = re.compile(r'register[^;=]*\basm\s*\(\s*"\$|\basm\s*(?:volatile|__volatile__)?\s*\(\s*""')


def nudge(path):
    """Whether the file has a register pin or an empty asm statement (the status page counts them)."""
    try:
        return bool(NUDGE.search(open(path).read()))
    except OSError:
        return False

def coverage():
    """{name: row} of the coverage map, the row's numbers as ints."""
    rows = {}
    with open(MAP, newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            for k in ("bytes", "instructions", "ran", "branches", "both_ways"):
                r[k] = int(r[k])
            rows[r["name"]] = r
    return rows


def notes():
    """{name: the file that holds it, or ""} from research/status-notes.tsv."""
    out = {}
    if os.path.exists(NOTES):
        with open(NOTES) as f:
            for line in f:
                p = line.rstrip("\n").split("\t")
                if len(p) >= 2 and not line.startswith(("#", "name\t")):
                    out[p[0]] = p[1]
    return out


def checked(files):
    """{function: (file, MATCH | NO MATCH | WRONG ADDRESS, words differing or 0)} from match_check.py."""
    r = subprocess.run([sys.executable, os.path.join(HERE, "match_check.py"), "-j", "20"] + files,
                       capture_output=True, text=True, cwd=ROOT)
    out = {}
    for line in r.stdout.splitlines() + r.stderr.splitlines():
        m = RESULT.match(line)
        if m:
            out[m.group(2)] = (m.group(1), m.group(3), int(m.group(4) or 0) if m.group(3) == "NO MATCH" else 0)
    if not out:
        sys.exit("status.py: match_check.py gave no results: " + (r.stderr or r.stdout).strip()[-300:])
    return out


def marked(path):
    """The verdict a file's first line gives: MATCH, NO MATCH (it says UNCHECKED) or None (written for the replays)."""
    with open(os.path.join(ROOT, path), errors="replace") as f:
        at = verdict.find(f.read())
    return at[2] if at else None


def state(cov, check, mark, inside):
    """A function's state (the docstring's), from its coverage row, its match_check result (file, verdict, words)
    or None, its file's first-line verdict, and whether the notes place it in another file."""
    if check is None:
        return "inside" if inside else "missing"
    if check[1] == "MATCH":
        return "match"
    if mark == "NO MATCH" or cov["ran"] == 0:
        return "unchecked"
    if cov["ran"] == cov["instructions"] and cov["both_ways"] == cov["branches"]:
        return "replays-all"
    return "replays-part"


def rows():
    cov = coverage()
    files = sorted(os.path.relpath(p, ROOT) for p in glob.glob(os.path.join(ROOT, "src", "*.c")))
    check = checked(files)
    marks = {f: marked(f) for f in files}
    held = notes()
    out = []
    for name, c in cov.items():
        k = check.get(name)
        st = state(c, k, marks.get(k[0]) if k else None, name in held)
        out.append({"address": c["address"], "name": name, "bytes": c["bytes"], "state": st,
                    "file": k[0] if k else held.get(name, ""), "match_check": k[1] if k else "",
                    "words_differ": k[2] if k and k[1] == "NO MATCH" else "",
                    "instructions": c["instructions"], "ran": c["ran"], "branches": c["branches"],
                    "both_ways": c["both_ways"], "cited": c["cited"], "part": c["part"] or "(not in the notes)"})
    return out


def pct(n, of):
    return f"{100 * n / of:.0f}%" if of else "-"


def markdown(table):
    by = collections.defaultdict(list)
    for r in table:
        by[r["state"]].append(r)
    total, total_bytes = len(table), sum(r["bytes"] for r in table)
    try:
        with open(MAP_NOTES) as f:
            age = f.readline().strip().lstrip("# ")
    except OSError:
        age = "research/coverage-map.tsv"
    lines = ["# Where the functions stand", "",
             "Generated by `scripts/status.py` from the tree (`match_check.py` over every file in `src/`, and the "
             f"coverage map: \"{age}\"); don't edit by hand. Regenerate it after a round. A row per function: "
             "`build/status.tsv`, written by the same run.", "",
             "| State | Functions | | Bytes | |", "|---|---|---|---|---|"]

    def row(label, some, bold=False):
        n, b = len(some), sum(r["bytes"] for r in some)
        cells = [label, str(n), pct(n, total), str(b), pct(b, total_bytes)]
        if bold:
            cells = [f"**{c}**" for c in cells]
        lines.append("| " + " | ".join(cells) + " |")

    for st in STATES:
        row(SAYS[st], by[st])
        if st == PROVEN[-1]:
            row("Proven on every path (the two above)", [r for r in table if r["state"] in PROVEN], bold=True)
    row("All the game's functions", table, bold=True)
    nudged = [r for r in by["match"] if r["file"] and nudge(r["file"])]
    lines += ["", f"Of the {len(by['match'])} that match, {len(nudged)} do so with a compiler nudge: a register pin "
                  "(`register ... asm(\"$n\")`) or an empty `asm` statement in the file, which writes no instruction but "
                  "steers GCC's register choice or order (allowed as a last resort, the owner 2026-11-12; a later pass "
                  "tries to replace them with plain C)."]
    part = by["replays-part"]
    unrun = sum(r["instructions"] - r["ran"] for r in part)
    lines += ["", f"In the {len(part)} functions the replays run only in part, {unrun} of "
                  f"{sum(r['instructions'] for r in part)} instructions never run "
                  f"({pct(unrun, sum(r['instructions'] for r in part))}): written from the disassembly, checked by nothing."]

    lines += ["", "## By part (the port's notes)", "",
              "| Part | Functions | Proven on every path | Replays, in part | Unchecked | Not written |", "|---|---|---|---|---|---|"]
    parts = collections.defaultdict(list)
    for r in table:
        parts[r["part"]].append(r)
    for p in sorted(parts):
        some = parts[p]
        n = collections.Counter(r["state"] for r in some)
        lines.append(f"| {p} | {len(some)} | {n['match'] + n['replays-all']} ({pct(n['match'] + n['replays-all'], len(some))}) "
                     f"| {n['replays-part']} | {n['unchecked']} | {n['missing']} |")

    def listing(title, some, cells, head, why):
        lines.extend(["", f"## {title}", "", why, "", "| " + " | ".join(head) + " |", "|" + "---|" * len(head)])
        for r in some[:LIST]:
            lines.append("| " + " | ".join(str(c) for c in cells(r)) + " |")
        if len(some) > LIST:
            lines.append(f"\n{len(some) - LIST} more: `build/status.tsv`.")

    cited = lambda r: 0 if r["cited"] else 1   # noqa: E731
    missing = sorted(by["missing"], key=lambda r: -r["bytes"])
    listing(f"Not written: {len(missing)}", missing,
            lambda r: (f"`{r['name']}`", r["address"], r["bytes"], f"{r['ran']} of {r['instructions']}", r["cited"] or ""),
            ["Function", "Address", "Bytes", "Instructions the replays run", "Cited by the port"],
            "Largest first. One the replays run can be checked by `swap_check.py` as soon as it is written.")
    unchecked = sorted(by["unchecked"], key=lambda r: (r["words_differ"] if r["words_differ"] != "" else 10**9, r["name"]))
    listing(f"Unchecked: {len(unchecked)}", unchecked,
            lambda r: (f"`{r['name']}`", r["words_differ"], r["bytes"], r["cited"] or ""),
            ["Function", "Words differing", "Bytes", "Cited by the port"],
            "Nearest to a match first (`research/matching-run/`, `research/permuter/`).")
    near = sorted((r for r in part if r["words_differ"] != "" and r["words_differ"] <= NEAR),
                  key=lambda r: (cited(r), r["words_differ"], r["name"]))
    listing(f"Run only in part by the replays, and within {NEAR} words of a match: {len(near)}", near,
            lambda r: (f"`{r['name']}`", r["words_differ"], f"{r['instructions'] - r['ran']} of {r['instructions']}", r["cited"] or ""),
            ["Function", "Words differing", "Instructions never run", "Cited by the port"],
            "The cheapest to prove on every path: a match needs no replay. The port's cited ones first.")
    far = sorted((r for r in part if r not in near), key=lambda r: (cited(r), -(r["instructions"] - r["ran"])))
    listing(f"Run only in part by the replays, not near a match: {len(far)}", far,
            lambda r: (f"`{r['name']}`", f"{r['instructions'] - r['ran']} of {r['instructions']}",
                       f"{r['both_ways']} of {r['branches']}", r["cited"] or ""),
            ["Function", "Instructions never run", "Branches both ways", "Cited by the port"],
            "What new play (or an input made for the branch, `research/inputs/`) would prove. The port's cited ones "
            "first, the most unrun first.")
    return "\n".join(lines) + "\n"


def main(argv):
    table = rows()
    text = markdown(table)
    if "--check" in argv:
        try:
            with open(OUT_MD) as f:
                same = f.read() == text
        except OSError:
            same = False
        print("research/status.md is the tree's" if same else
              "research/status.md is not the tree's: python3 scripts/status.py")
        return 0 if same else 1
    os.makedirs(os.path.dirname(OUT_TSV), exist_ok=True)
    with open(OUT_TSV, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(table[0]), delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(table, key=lambda r: int(r["address"], 16)))
    with open(OUT_MD, "w") as f:
        f.write(text)
    n = collections.Counter(r["state"] for r in table)
    print(f"{len(table)} functions: " + ", ".join(f"{n[s]} {s}" for s in STATES)
          + f"; proven on every path: {n['match'] + n['replays-all']} ({pct(n['match'] + n['replays-all'], len(table))})")
    print("research/status.md and build/status.tsv written")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
