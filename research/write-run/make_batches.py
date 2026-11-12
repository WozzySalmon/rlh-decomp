"""make_batches.py: the writing run's work list (2026-11-11), from build/status.tsv (scripts/status.py).

Every game function with no C yet (state `missing`; all are reached by the replays, the draw pass's mostly), in
address order, cut into batches of neighbours (one file's region shares its records and globals): up to 4
functions and 2400 bytes a batch, a function over 1600 bytes alone. Writes work.tsv beside this script.
"""
import csv
import os

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
rows = [r for r in csv.DictReader(open(os.path.join(REPO, "build", "status.tsv")), delimiter="\t")
        if r["state"] == "missing"]
rows.sort(key=lambda r: int(r["address"], 16))
batches, cur, size = [], [], 0
for r in rows:
    b = int(r["bytes"])
    if cur and (b > 1600 or size + b > 2400 or len(cur) == 4 or int(cur[-1]["bytes"]) > 1600):
        batches.append(cur)
        cur, size = [], 0
    cur.append(r)
    size += b
if cur:
    batches.append(cur)
with open(os.path.join(HERE, "work.tsv"), "w") as f:
    f.write("batch\taddress\tname\tfile\tbytes\tinstructions_run\tcited\tpart\n")
    for i, batch in enumerate(batches, 1):
        for r in batch:
            f.write(f"w{i:02d}\t{r['address']}\t{r['name']}\tsrc/{r['name']}.c\t{r['bytes']}\t"
                    f"{r['ran']} of {r['instructions']}\t{r['cited']}\t{r['part']}\n")
print(f"{len(rows)} functions in {len(batches)} batches")
