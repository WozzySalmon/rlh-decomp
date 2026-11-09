"""make_batches.py OBJDIR: writes batches.tsv, the matching run's work list (2026-11-08).

Every game function the replays never reach (coverage-map.tsv: ran 0) that no src/ file defines (OBJDIR: every
src/ file built, as linkhash.py builds them), in address order, cut into batches of neighbours (likely one original
file, so one helper sees its shared data) of at most 25 functions or 6 KB; a function over 6 KB is a batch alone.
Batches holding functions the port cites go first. Known not-C functions are left out (research/matching-trial).
"""
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
NOT_C = {"entry": "crt0 startup assembly", "matrix_copy_rows": "a fragment jumping into another function's tail"}
objdir = sys.argv[1]
defined = set()
for f in os.listdir(objdir):
    if f.endswith(".o"):
        for l in subprocess.run(["mips-linux-gnu-nm", "--defined-only", os.path.join(objdir, f)], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in "Tt":
                defined.add(p[2])
rows = [l.rstrip("\n").split("\t") for l in open(os.path.join(ROOT, "research", "coverage-map.tsv"))][1:]
todo = sorted((int(r[0], 16), r) for r in rows if int(r[4]) == 0 and r[1] not in defined and r[1] not in NOT_C)
trial = {f[:-2] for f in os.listdir(os.path.join(ROOT, "research", "matching-trial")) if f.endswith(".c")}
batches, cur, size = [], [], 0
for a, r in todo:
    z = int(r[2])
    if cur and (len(cur) >= 25 or size + z > 6144):
        batches.append(cur); cur, size = [], 0
    cur.append(r); size += z
if cur:
    batches.append(cur)
batches.sort(key=lambda b: (-sum(1 for r in b if r[9]), int(b[0][0], 16)))
with open(os.path.join(HERE, "batches.tsv"), "w") as f:
    f.write("batch\taddress\tname\tbytes\tinstructions\tcited\tpart\tnote\n")
    for k, b in enumerate(batches, 1):
        for r in b:
            note = f"trial candidate: research/matching-trial/{r[1]}.c" if r[1] in trial else ""
            f.write(f"{k:02d}\t{r[0]}\t{r[1]}\t{r[2]}\t{r[3]}\t{r[9]}\t{r[10]}\t{note}\n")
print(len(todo), "functions in", len(batches), "batches")
