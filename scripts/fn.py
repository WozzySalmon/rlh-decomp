"""fn.py ADDR|NAME : one function's disassembly, calls and globals named, plus the port's citations.

Reads the ELF and the port's local-reference/ghidra-symbols.json (`paths.py`).
"""
import json, re, subprocess, sys, os, bisect
from paths import REPO, ELF
sym = json.load(open(REPO + "/local-reference/ghidra-symbols.json"))
fs = sorted(sym["functions"])
fname = {a: n for a, n in fs}
byname = {n: a for a, n in fs}
data = sorted((a, s, n) for a, s, n in sym["data"] if a >= 0x100000)
daddr = [d[0] for d in data]

def dname(x):
    i = bisect.bisect_right(daddr, x) - 1
    if i >= 0:
        a, s, n = data[i]
        if a <= x < a + max(s, 1) and not n.startswith("DAT_"):
            return n + ("" if x == a else "+%#x" % (x - a))
    return None

arg = sys.argv[1]
start = int(arg, 16) if arg.startswith("0x") else byname[arg]
i = [a for a, _ in fs].index(start)
end = fs[i + 1][0]
out = subprocess.run(["mips-linux-gnu-objdump", "-d", "-M", "no-aliases", "-m", "mips:5900",
                      "-z", "--start-address=%#x" % start, "--stop-address=%#x" % end, ELF],
                     capture_output=True, text=True).stdout
print("# %s %#x, %d bytes, %d instructions" % (fname[start], start, end - start, (end - start) // 4))
# Known register values (2026-11-08: an addiu or addu onto a lui'd base is followed, not dropped): lui, addiu, ori,
# addu/daddu of known values (or a move from one), and anything else that writes a register forgets it, as a call
# forgets the caller-saved ones (after its delay slot).
val = {}
NO_DEST = ("s", "b", "j")   # stores, branches, jumps (jal/jalr handled apart): they write no register named first
CALLER_SAVED = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "ra"}
forget_after = False
for line in out.splitlines():
    m = re.match(r"^\s+([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\s*(.*)$", line)
    if not m:
        continue
    a, op, args = int(m.group(1), 16), m.group(2), m.group(3)
    p = [x.strip() for x in args.split(",")]
    note = ""
    known = None              # the destination's new value, when known
    if op in ("jal", "j"):
        t = int(args, 16)
        note = fname.get(t, "")
    elif op == "lui":
        known = int(p[1], 16) << 16
    else:
        mm = re.search(r"(-?\d+)\((\w+)\)$", args)
        if mm and mm.group(2) in val:
            x = (val[mm.group(2)] + int(mm.group(1))) & 0xffffffff
            note = "%#x %s" % (x, dname(x) or "")
        elif op == "addiu" and len(p) == 3 and p[1] in val:
            known = (val[p[1]] + int(p[2])) & 0xffffffff
            if known >= 0x10000:          # an address, not a counter
                note = "%#x %s" % (known, dname(known) or "")
        elif op == "ori" and len(p) == 3 and p[1] in val:
            known = val[p[1]] | int(p[2], 0)
        elif op in ("addu", "daddu", "or") and len(p) == 3:
            v1, v2 = (0 if r == "zero" else val.get(r) for r in p[1:])
            if v1 is not None and v2 is not None:
                known = ((v1 + v2) if op != "or" else (v1 | v2)) & 0xffffffff
                if v1 and v2:
                    note = "%#x %s" % (known, dname(known) or "")
        elif "(gp)" in args:
            off = int(re.search(r"(-?\d+)\(gp\)", args).group(1))
            x = 0x416f70 + off  # gp, set by the entry point at 0x10005c
            note = "gp %#x %s" % (x, dname(x) or "")
    if op not in ("jal", "jalr") and not op.startswith(NO_DEST) and p and re.fullmatch(r"[a-z][a-z0-9]", p[0]) and p[0] not in ("zero", "sp", "gp"):
        if known is None:
            val.pop(p[0], None)
        else:
            val[p[0]] = known
    if forget_after:
        for r in CALLER_SAVED:
            val.pop(r, None)
    forget_after = op in ("jal", "jalr")
    rel = "+%03x" % (a - start)
    print("%s %-8s %-30s %s" % (rel, op, args, ("; " + note) if note else ""))
cites = subprocess.run(["grep", "-rn", r"\b%s\b\|%#x" % (fname[start], start), REPO + "/crates", "--include=*.rs"],
                       capture_output=True, text=True).stdout.splitlines()
print("# port citations: %d" % len(cites))
for c in cites[:12]:
    print("#  " + c.replace(REPO + "/", "")[:200])
