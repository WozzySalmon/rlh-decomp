"""status.py [--check] [--from FILE]: where every game function stands, from the tree as it is.

Writes research/status.md (the counts and the work lists; committed) and build/status.tsv (a row per function; not
committed). --check writes nothing and says whether research/status.md is the tree's (exit 1 when it isn't). --from: the
output of a match_check.py run over every file in src/, so it isn't run again (scripts/check.sh).

A function's state comes from two things the repository already has: match_check.py over every file in src/
(about 40 s), and the coverage map (research/coverage-map.tsv: what the replays ran of the original's function).

    match        its C compiles to the original's words, every address right: every path is proven
    match-forced the same, but only with a compiler trick in its file (forced(): a register pin, an empty or
                 move-only asm statement, a volatile local, or a volatile view of a variable, `*(volatile T *)&x`,
                 outside a busy-wait's loop condition, unless RULED_ORIGINAL has it), so its C shows what GCC did,
                 not what was written
    replays-all  no match, but the replays run every instruction of it and every branch both ways (swap_check.py
                 found it SAME): every path is proven
    replays-part SAME on the paths the replays reach; part of it never runs, so that part is unproven
    unchecked    written, and no check holds: its comment starts with UNCHECKED (no match, and how far off), or the
                 replays never reach it
    inside       no file of its own, on purpose: research/status-notes.tsv says where it is and why (a jump-table
                 case the export lists as a function, which is in its owner's file; a fragment or crt0, not C)
    missing      not written

A file that matches doesn't say so: a comment that doesn't start with UNCHECKED promises a match, which scripts/check.sh
holds it to. This script doesn't run the replays; the coverage map's age is its own (said in the output).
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

MAP = os.path.join(ROOT, "research", "coverage-map.tsv")
MAP_NOTES = os.path.join(ROOT, "research", "coverage-map.md")
NOTES = os.path.join(ROOT, "research", "status-notes.tsv")
OUT_MD = os.path.join(ROOT, "research", "status.md")
OUT_TSV = os.path.join(ROOT, "build", "status.tsv")
RESULT = re.compile(r"^(src/\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|UNCHECKED ADDRESS)(?: \((\d+) word)?")
STATES = ["match", "match-forced", "replays-all", "replays-part", "unchecked", "inside", "missing"]
SAYS = {
    "match": "Matches the original byte for byte, in plain C",
    "match-forced": "Matches byte for byte only with a compiler trick (`forced()` in `status.py`)",
    "replays-all": "No match, but the replays run every instruction and every branch both ways",
    "replays-part": "Same on the paths the replays reach; part of it never runs",
    "unchecked": "Written, no check holds (no match, and no replay check of its code as it is)",
    "inside": "No file of its own, on purpose: a jump-table case in its owner's file, or not C (`status-notes.tsv`)",
    "missing": "Not written",
}
PROVEN = ("match", "match-forced", "replays-all")
NEAR = 20        # "close to a match": this many differing words or fewer
LIST = 20        # rows of a work list



ASM = r'\b(?:__asm__|asm)\s*(?:__volatile__|volatile)?\s*\(\s*'
FORCED = re.compile(
    r'register[^;=]*\b(?:__asm__|asm)\s*\(\s*"\$'            # a variable pinned to a register: register int x asm("$5")
    + '|' + ASM + '""'                                            # an empty asm statement: writes nothing, but GCC may not
                                                                  # move code across it or fold the values it names
    + '|' + ASM + r'"(?:\s*(?:move|mov\.s)\s[^"\\]*(?:\\n\\t)?)+"',  # asm that only copies one register to another
    re.M)
VOLATILE_LOCAL = re.compile(r'^[ \t]+(?:const\s+)?volatile\s+[A-Za-z_]', re.M)   # its loads and stores keep their order
# a volatile view of a variable or field, `*(volatile T *)&x` (2026-11-21, the Gemini 4 Neon audit: 23 files steer
# GCC's order with one, as a volatile local does), but not of a constant address (a hardware register) and not
# in a loop's condition (a busy-wait on a flag something else sets: the original's code needs it as much)
VOLATILE_VIEW = re.compile(r'\(\s*(?:const\s+)?volatile\s+(?:const\s+)?[A-Za-z_][\w\s]*?\*+\s*\)'
                           r'\s*(?!\(?\s*(?:0x[0-9A-Fa-f]+|\d+)\b)')
LOOP_CONDITION = re.compile(r'\b(?:while|for)\s*\([^;{}]*$')     # the line up to the view
# The files whose volatile is the original's own, so no trick: GPT-6.3 Astra's ruling, which the owner asked for on
# 2026-12-26 (research/matching/volatile-ruling.md: the evidence for each). A volatile anywhere else counts until it
# is ruled on too. The packet renderers aren't here: the same ruling put theirs in packet.h's PacketQuad.
RULED_ORIGINAL = {
    "actor_draw_pass", "anim_compressed_key_add", "anim_compressed_key_interpolate", "bsp_insert_polygon",
    "effect_set_matrix", "emitter_spawn", "player_lockon_move", "sound_out_of_range", "sound_positional_falloff",
    "water_surface_rebuild",
}
MARKED = re.compile(r"/\* \w+ 0x[0-9a-f]+: UNCHECKED \(")          # how the comment of a file that doesn't match starts
SOFT = re.compile(r'\bnudge\b', re.I)


def forced(path):
    """Whether a file uses a compiler trick that no programmer of the original would have written: these steer GCC's
    register choice or instruction order by force. Asm that does real work (the VU0 vector instructions, sq) is not
    counted: the original's programmers wrote such asm too."""
    try:
        with open(os.path.join(ROOT, path)) as f:
            text = f.read()
    except OSError:
        return False
    if FORCED.search(text):
        return True
    if os.path.splitext(os.path.basename(path))[0] in RULED_ORIGINAL:
        return False
    if VOLATILE_LOCAL.search(text):
        return True
    code = re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    for m in VOLATILE_VIEW.finditer(code):
        line = code[code.rfind("\n", 0, m.start()) + 1:m.start()]
        if not LOOP_CONDITION.search(line):
            return True
    return False


def soft(path):
    """Whether a file's comments name a softer nudge: plain C (a block or a variable of its own, an order of
    statements) chosen to steer GCC. Plausible code, but chosen for the compiler; the page counts them."""
    try:
        with open(os.path.join(ROOT, path)) as f:
            return bool(SOFT.search(f.read()))
    except OSError:
        return False


def cxx(path):
    """Whether a file is built as C++ (rlh.h's BUILT_AS_CXX: its words can't come from C)."""
    try:
        with open(os.path.join(ROOT, path)) as f:
            return bool(re.search(r"^#define BUILT_AS_CXX\b", f.read(), re.M))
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


def checked(files, results=None):
    """{function: (file, MATCH | NO MATCH | WRONG ADDRESS, words differing or 0)} from match_check.py, or from its
    output in the file RESULTS."""
    if results:
        with open(results) as f:
            said = f.read()
    else:
        r = subprocess.run([sys.executable, os.path.join(HERE, "match_check.py")] + files, capture_output=True, text=True, cwd=ROOT)
        said = r.stdout + r.stderr
    out = {}
    for line in said.splitlines():
        m = RESULT.match(line)
        if m:
            out[m.group(2)] = (m.group(1), m.group(3), int(m.group(4) or 0) if m.group(3) == "NO MATCH" else 0)
    if not out:
        sys.exit("status.py: match_check.py gave no results: " + said.strip()[-300:])
    return out


def marked(path):
    """NO MATCH when the file's comment starts with UNCHECKED, else None."""
    with open(os.path.join(ROOT, path), errors="replace") as f:
        return "NO MATCH" if MARKED.match(f.read()) else None


def state(cov, check, mark, inside, trick=False):
    """A function's state (the docstring's), from its coverage row, its match_check result (file, verdict, words)
    or None, its file's first-line verdict, whether the notes place it in another file, and whether its file uses
    a compiler trick (forced())."""
    if check is None:
        return "inside" if inside else "missing"
    if check[1] == "MATCH":
        return "match-forced" if trick else "match"
    if mark == "NO MATCH" or cov["ran"] == 0:
        return "unchecked"
    if cov["ran"] == cov["instructions"] and cov["both_ways"] == cov["branches"]:
        return "replays-all"
    return "replays-part"


def rows(results=None):
    cov = coverage()
    files = sorted(os.path.relpath(p, ROOT) for p in glob.glob(os.path.join(ROOT, "src", "*.c")))
    check = checked(files, results)
    marks = {f: marked(f) for f in files}
    held = notes()
    out = []
    for name, c in cov.items():
        k = check.get(name)
        st = state(c, k, marks.get(k[0]) if k else None, name in held, bool(k) and forced(k[0]))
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
            row("Proven on every path (the three above)", [r for r in table if r["state"] in PROVEN], bold=True)
    row("All the game's functions", table, bold=True)
    softer = [r for r in by["match"] if r["file"] and soft(r["file"])]
    lines += ["", f"A forced match builds the same game, but its C shows what GCC did, not what the original's "
                  "programmers wrote: a register pin (`register ... asm(\"$n\")`), an empty or move-only `asm` "
                  "statement, or a volatile local not ruled the original's own (`RULED_ORIGINAL`) steers the compiler by "
                  "force (allowed as a last resort, the owner "
                  "2026-11-12; a later pass replaces them with plain C, after the rest match: the owner 2026-11-19). "
                  f"Of the {len(by['match'])} plain-C matches, {len(softer)} carry a comment naming a softer nudge "
                  "(a block or a variable of its own, chosen for the compiler): plausible code, worth a look in that pass."
                  f" {sum(bool(r['file']) and cxx(r['file']) for r in by['match'])} are built as C++, as the original was "
                  "(inferred), since their words can't come from C (`BUILT_AS_CXX` in `include/rlh.h`; the owner 2026-12-23)."]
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
        proven = sum(n[s] for s in PROVEN)
        lines.append(f"| {p} | {len(some)} | {proven} ({pct(proven, len(some))}) "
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
            "Nearest to a match first (`research/matching/open/`, `scripts/permuter/`).")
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
    table = rows(argv[argv.index("--from") + 1] if "--from" in argv else None)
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
    try:
        import progress_map
        progress_map.generate()
    except Exception as exc:
        print(f"warning: could not update build/progress.html: {exc}", file=sys.stderr)
    n = collections.Counter(r["state"] for r in table)
    proven = sum(n[s] for s in PROVEN)
    print(f"{len(table)} functions: " + ", ".join(f"{n[s]} {s}" for s in STATES)
          + f"; proven on every path: {proven} ({pct(proven, len(table))})")
    print("research/status.md and build/status.tsv written")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
