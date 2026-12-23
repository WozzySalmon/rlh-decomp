"""close_cut.py BATCH...: close a batch whose helper was cut off (the Claude rate limit, 2026-11-15).

For each batch: keeps the changed src files that MATCH, saves the others to build/pass2/BATCH/ and puts them back
(git checkout in the tree), and writes the tree's results file: one row a function of the batch."""
import os
import re
import shutil
import subprocess
import sys

REPO = "/root/projects/rlh-decomp"
WORK = os.path.join(REPO, "research/replay-match/work.tsv")
env = dict(os.environ, RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)",
           RLH_PORT="/root/projects/run_like_hell_bevy")


def verdict(tree, f):
    r = subprocess.run(["python3", "scripts/match_check.py", f], cwd=tree, env=env, capture_output=True, text=True)
    last = (r.stdout.strip().split("\n") or [""])[-1]
    if ": MATCH" in last:
        return "MATCH", None
    m = re.search(r"NO MATCH \((\d+) word", last)
    return "NO MATCH", int(m.group(1)) if m else None


for b in sys.argv[1:]:
    tree = os.path.join(REPO, "build/trees", b)
    rows = [l.rstrip("\n").split("\t") for l in open(WORK) if l.startswith(b + "\t")]
    changed = subprocess.run(["git", "status", "--porcelain", "--", "src"], cwd=tree,
                             capture_output=True, text=True).stdout.split("\n")
    changed = {l[3:].strip() for l in changed if l.strip()}
    out = [f"# Matching the replay-checked, batch {b}", "",
           "The helper (Sonnet) was cut off by the Claude rate limit before it wrote this file; the lead wrote it "
           "from what the tree held (2026-11-15). Owner, 2026-11-15: no more Sonnet helpers.", "",
           "| function | before | after | runs | what made it match, or how close and what is left |",
           "|---|---|---|---|---|"]
    for row in rows:
        name, f, before = row[1], row[2], row[3]
        bef = f"NO MATCH {before}"
        if f not in changed:
            v, n = verdict(tree, f)
            if v == "MATCH":
                out.append(f"| {name} | MATCH | MATCH | 0 | matched already, before the batch ran |")
            else:
                out.append(f"| {name} | {bef} | {bef} | ? | not reached before the cut-off: left as it was |")
            continue
        v, n = verdict(tree, f)
        if v == "MATCH":
            first = open(os.path.join(tree, f), errors="replace").readline()
            why = first.split("since", 1)[1] if "since" in first else first
            why = why.strip().rstrip("*/").strip().replace("|", "/")
            why = re.split(r"(?<=[a-z0-9)`])\. ", why)[0][:400]
            out.append(f"| {name} | {bef} | MATCH | ? | since {why} |")
        else:
            keep = os.path.join(REPO, "build/pass2", b)
            os.makedirs(keep, exist_ok=True)
            shutil.copy(os.path.join(tree, f), os.path.join(keep, os.path.basename(f)))
            subprocess.run(["git", "checkout", "--", f], cwd=tree, check=True)
            out.append(f"| {name} | {bef} | {bef} | ? | cut off mid-work: its draft ({n} words differ) is in "
                       f"build/pass2/{b}/, not kept |")
    out += ["", "## Header changes for the lead", "", "None (the helper was cut off).", "",
            "## Far off", "", "none", ""]
    res = os.path.join(tree, "research/replay-match/results", b + ".md")
    os.makedirs(os.path.dirname(res), exist_ok=True)
    open(res, "w").write("\n".join(out))
    print("\n".join(out[5:5 + len(rows) + 1]))
