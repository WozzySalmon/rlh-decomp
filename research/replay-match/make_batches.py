"""make_batches.py: the work list for matching the replay-checked functions (2026-11-11), from build/status.tsv.

The functions the replays run only in part (state `replays-part`: SAME on the paths they reach, but part of the
code never runs), closest to a match first, so that a match proves the rest. Batches: up to 4 functions and 240
words differing a batch; a function over 200 words alone. Writes work.tsv beside this script.
"""
import csv
import os

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
rows = [r for r in csv.DictReader(open(os.path.join(REPO, "build", "status.tsv")), delimiter="\t")
        if r["state"] == "replays-part" and r["words_differ"]]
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
with open(os.path.join(HERE, "work.tsv"), "w") as f:
    f.write("batch\tname\tfile\twords_differ\tbytes\tinstructions_run\tcited\tpart\n")
    for i, batch in enumerate(batches, 1):
        for r in batch:
            f.write(f"r{i:03d}\t{r['name']}\t{r['file']}\t{r['words_differ']}\t{r['bytes']}\t"
                    f"{r['ran']} of {r['instructions']}\t{r['cited']}\t{r['part']}\n")
print(f"{len(rows)} functions in {len(batches)} batches")
