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
                      "--start-address=%#x" % start, "--stop-address=%#x" % end, ELF],
                     capture_output=True, text=True).stdout
print("# %s %#x, %d bytes, %d instructions" % (fname[start], start, end - start, (end - start) // 4))
hi = {}
for line in out.splitlines():
    m = re.match(r"^\s+([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\s*(.*)$", line)
    if not m:
        continue
    a, op, args = int(m.group(1), 16), m.group(2), m.group(3)
    note = ""
    if op in ("jal", "j"):
        t = int(args, 16)
        note = fname.get(t, "")
    elif op == "lui":
        r, v = args.split(",")
        hi[r] = int(v, 16) << 16
    else:
        mm = re.search(r"(-?\d+)\((\w+)\)$", args)
        if mm and mm.group(2) in hi:
            x = (hi[mm.group(2)] + int(mm.group(1))) & 0xffffffff
            note = "%#x %s" % (x, dname(x) or "")
        elif op == "addiu":
            p = args.split(",")
            if len(p) == 3 and p[1] in hi:
                x = (hi[p[1]] + int(p[2])) & 0xffffffff
                note = "%#x %s" % (x, dname(x) or "")
        elif "(gp)" in args:
            off = int(re.search(r"(-?\d+)\(gp\)", args).group(1))
            x = 0x416f70 + off  # gp, set by the entry point at 0x10005c
            note = "gp %#x %s" % (x, dname(x) or "")
    rel = "+%03x" % (a - start)
    print("%s %-8s %-30s %s" % (rel, op, args, ("; " + note) if note else ""))
cites = subprocess.run(["grep", "-rn", r"\b%s\b\|%#x" % (fname[start], start), REPO + "/crates", "--include=*.rs"],
                       capture_output=True, text=True).stdout.splitlines()
print("# port citations: %d" % len(cites))
for c in cites[:12]:
    print("#  " + c.replace(REPO + "/", "")[:200])
