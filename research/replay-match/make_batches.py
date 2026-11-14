"""make_batches.py [--more]: the work list for matching the replay-checked functions (2026-11-11), from build/status.tsv.

The functions the replays run only in part (state `replays-part`: SAME on the paths they reach, but part of the
code never runs), closest to a match first, so that a match proves the rest. Batches: up to 4 functions and 240
words differing a batch; a function over 200 words alone. Writes work.tsv beside this script.

--more (2026-11-13, the matching run after the writing run): keeps the rows of the batches that were run (a
results file), drops those of the batches never run (r189 to r442 of the first list), and appends new batches,
numbered after the last batch ever listed, for every function that doesn't match (replays-part, replays-all and
unchecked), closest first, leaving out those decomp-permuter is still on (build/permuter's rows that came closer:
their batches come after it, from its tries). Run `scripts/status.py` first.

--permuter (2026-11-14, after the permuter's second run): keeps every row as it is (batches still running keep
their numbers) and appends batches for the functions --more left out: those the permuter came closer on that still
don't match and are in no batch yet. Their helpers start from research/permuter/tries/NAME.c.
"""
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
WORK = os.path.join(HERE, "work.tsv")
HEAD = "batch\tname\tfile\twords_differ\tbytes\tinstructions_run\tcited\tpart\n"
more = "--more" in sys.argv[1:]
permuter_only = "--permuter" in sys.argv[1:]
states = ("replays-part", "replays-all", "unchecked") if more or permuter_only else ("replays-part",)
rows = [r for r in csv.DictReader(open(os.path.join(REPO, "build", "status.tsv")), delimiter="\t")
        if r["state"] in states and r["words_differ"]]
first = 1
if permuter_only:
    old = [line.rstrip("\n").split("\t") for line in open(WORK)][1:]
    first = max(int(f[0][1:]) for f in old) + 1
    listed = {f[1] for f in old}
    kept = old
    closer = set()
    for r in csv.DictReader(open(os.path.join(REPO, "build", "permuter", "results.tsv")), delimiter="\t"):
        b, a = r.get("words_before", ""), r.get("words_best", "")
        if b.isdigit() and a.isdigit() and 0 < int(a) < int(b):
            closer.add(r["name"])
    rows = [r for r in rows if r["name"] in closer and r["name"] not in listed]
elif more:
    old = [line.rstrip("\n").split("\t") for line in open(WORK)][1:]
    first = max(int(f[0][1:]) for f in old) + 1
    done = {f[0] for f in old if os.path.exists(os.path.join(HERE, "results", f[0] + ".md"))}
    kept = [f for f in old if f[0] in done]
    permuter = set()
    results = os.path.join(REPO, "build", "permuter", "results.tsv")
    if os.path.exists(results):
        for r in csv.DictReader(open(results), delimiter="\t"):
            b, a = r.get("words_before", ""), r.get("words_best", "")
            if b.isdigit() and a.isdigit() and 0 < int(a) < int(b):
                permuter.add(r["name"])
    rows = [r for r in rows if r["name"] not in permuter]
rows.sort(key=lambda r: (int(r["words_differ"]), int(r["address"], 16)))
batches, cur, words = [], [], 0
for r in rows:
    w = int(r["words_differ"])
    if cur and (w > 200 or words + w > 240 or len(cur) == 4):
        batches.append(cur)
        cur, words = [], 0
    cur.append(r)
    words += w
if cur:
    batches.append(cur)
with open(WORK, "w") as f:
    f.write(HEAD)
    if more or permuter_only:
        f.writelines("\t".join(k) + "\n" for k in kept)
    for i, batch in enumerate(batches, first):
        for r in batch:
            f.write(f"r{i:03d}\t{r['name']}\t{r['file']}\t{r['words_differ']}\t{r['bytes']}\t"
                    f"{r['ran']} of {r['instructions']}\t{r['cited']}\t{r['part'] or r['state']}\n")
print(f"{len(rows)} functions in {len(batches)} batches" + (f", r{first:03d} to r{first + len(batches) - 1:03d}" if more or permuter_only else ""))
