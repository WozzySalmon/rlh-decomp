"""fn.py ADDR|NAME : one function's disassembly, calls and globals named, plus the port's citations.

Reads the ELF and the port's local-reference/ghidra-symbols.json (`paths.py`).

Register values (for the notes) follow the branches (2026-11-09; before that they ran straight down the listing,
which carried a fall-through value into a branch target and gave the first pass memcard_sjis_ranges' wrong address).
A value is known at an instruction when every path to it gives the same one; when only some do, the first path's
(a loop's entry) is shown with ~. A branch-likely's delay slot counts only on the taken path; a call forgets the
caller-saved registers after its delay slot; code reached only through a jump register (a switch's case) has the
values at the switch's `jr`; other code nothing reaches starts with nothing known.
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

NO_DEST = ("s", "b", "j")   # stores, branches, jumps (jal/jalr handled apart): they write no register named first
CALLER_SAVED = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "ra"}
COND = {"beq", "bne", "blez", "bgtz", "bltz", "bgez", "bltzal", "bgezal", "bc0f", "bc0t", "bc1f", "bc1t", "bc2f", "bc2t"}
LIKELY = {b + "l" for b in COND}
ORPHAN = "!orphan"   # a state key: the code has no edge in


def step(val, op, args):
    """(the values after the instruction, its note) from the values before it. A value is (number, sure): not sure
    when only some paths give it (the note then starts with ~)."""
    p = [x.strip() for x in args.split(",")]
    note = ""
    known = None              # the destination's new value, when known
    sure = True

    def get(r):
        return (0, True) if r == "zero" else val.get(r)

    def fmt(x, s):
        return ("" if s else "~") + "%#x %s" % (x, dname(x) or "")
    if op in ("jal", "j"):
        note = fname.get(int(args, 16), "")
    elif op == "lui":
        known = int(p[1], 16) << 16
    else:
        mm = re.search(r"(-?\d+)\((\w+)\)$", args)
        if mm and mm.group(2) in val:
            v, s = val[mm.group(2)]
            note = fmt((v + int(mm.group(1))) & 0xffffffff, s)
        elif op == "addiu" and len(p) == 3 and p[1] in val:
            v, sure = val[p[1]]
            known = (v + int(p[2])) & 0xffffffff
            if known >= 0x10000:          # an address, not a counter
                note = fmt(known, sure)
        elif op == "ori" and len(p) == 3 and p[1] in val:
            v, sure = val[p[1]]
            known = v | int(p[2], 0)
        elif op in ("addu", "daddu", "or") and len(p) == 3:
            a, b = get(p[1]), get(p[2])
            if a is not None and b is not None:
                known = ((a[0] + b[0]) if op != "or" else (a[0] | b[0])) & 0xffffffff
                sure = a[1] and b[1]
                if a[0] and b[0]:
                    note = fmt(known, sure)
        elif "(gp)" in args:
            off = int(re.search(r"(-?\d+)\(gp\)", args).group(1))
            x = 0x416f70 + off  # gp, set by the entry point at 0x10005c
            note = "gp %#x %s" % (x, dname(x) or "")
    out = val
    if op not in ("jal", "jalr") and not op.startswith(NO_DEST) and p and re.fullmatch(r"[a-z][a-z0-9]", p[0]) \
            and p[0] not in ("zero", "sp", "gp"):
        out = dict(val)
        if known is None:
            out.pop(p[0], None)
        else:
            out[p[0]] = (known, sure)
    return out, note


def target(op, args):
    return int(args.split(",")[-1], 16) if op in COND or op in LIKELY or op in ("j", "jal") else None


def edges(insns, i):
    """[(successor index, state transform)] of the branch or jump at i, its delay slot i + 1 included: each
    transform takes (the state before the branch, the state after its delay slot)."""
    a, op, args = insns[i]
    at = {x[0]: k for k, x in enumerate(insns)}
    t = target(op, args)
    after = (lambda before, slot: slot)
    nxt = i + 2
    if op in ("jal", "jalr"):
        return [(nxt, lambda before, slot: {r: v for r, v in slot.items() if r not in CALLER_SAVED})]
    if op in ("jr", "j"):
        return [] if op == "jr" or t not in at else [(at[t], after)]
    if op == "beq" and args.startswith("zero,zero,"):
        return [(at[t], after)] if t in at else []
    out = [(at[t], after)] if t in at else []
    if op in LIKELY:   # not taken: the delay slot is annulled
        out.append((nxt, lambda before, slot: before))
    else:
        out.append((nxt, after))
    return out


def flow(insns):
    """The known values at each instruction, as {index: {register: (value, sure)}}: at a join, what the forward paths
    agree on, and where they don't, the first one's value, not sure (a pointer a loop steps shows its first pass,
    with ~); a block reached only by a back edge (an inverted loop's body) takes its back edges' values."""
    n = len(insns)
    is_branch = [op in COND or op in LIKELY or op in ("j", "jal", "jr", "jalr") for _, op, _ in insns]
    incoming = {k: [] for k in range(n)}     # k: [(source index, state getter)]
    out = {}
    for i in range(n):
        if i > 0 and is_branch[i - 1]:
            continue                                   # a delay slot: its edges are the branch's
        if is_branch[i] and i + 1 < n:
            incoming[i + 1].append((i, lambda i=i: out.get(i)))
            for k, f in edges(insns, i):
                if k < n:
                    incoming[k].append((i, lambda i=i, f=f: None if out.get(i) is None or out.get(i + 1) is None
                                        else f(out[i], out[i + 1])))
        elif i + 1 < n:
            incoming[i + 1].append((i, lambda i=i: out.get(i)))

    def meet(states):
        """What the paths agree on; where they don't, the first path's value (the lowest source: a loop's entry),
        marked not sure."""
        states = [s for s in states if s is not None]
        if not states:
            return None
        live = [s for s in states if ORPHAN not in s]
        states = live or states                 # code nothing reaches counts only where nothing else does
        first = states[0]
        out = {}
        for r, (v, s) in first.items():
            others = [q.get(r) for q in states[1:]]
            agree = all(o is not None and o[0] == v for o in others)
            out[r] = (v, s and agree and all(o[1] for o in others))
        return out

    switches = [i for i, (_, op, args) in enumerate(insns) if op == "jr" and args.strip() != "ra"]
    ins = {}
    for _ in range(20):
        before = dict(ins)
        for k in range(n):
            if k == 0:
                state = {}
            elif not incoming[k]:
                # no edge in: a switch's case (the dispatch's values), or code nothing reaches (nothing known, and
                # marked, so a join it falls into ignores it)
                state = (meet(out.get(j + 1) for j in switches) if switches else None) or {ORPHAN: (0, True)}
            else:
                # None: no path to it worked out yet (skipped by the meets, not taken as nothing known)
                state = meet(g() for src, g in incoming[k] if src < k)
                if state is None:
                    state = meet(g() for src, g in incoming[k] if src >= k)
            ins[k] = state
            out[k] = None if state is None else step(state, insns[k][1], insns[k][2])[0]
        if ins == before:
            break
    return {k: v for k, v in ins.items() if v is not None}


def main():
    arg = sys.argv[1]
    start = int(arg, 16) if arg.startswith("0x") else byname[arg]
    i = [a for a, _ in fs].index(start)
    end = fs[i + 1][0]
    out = subprocess.run(["mips-linux-gnu-objdump", "-d", "-M", "no-aliases", "-m", "mips:5900",
                          "-z", "--start-address=%#x" % start, "--stop-address=%#x" % end, ELF],
                         capture_output=True, text=True).stdout
    print("# %s %#x, %d bytes, %d instructions" % (fname[start], start, end - start, (end - start) // 4))
    insns = []
    for line in out.splitlines():
        m = re.match(r"^\s+([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\s*(.*)$", line)
        if m:
            insns.append((int(m.group(1), 16), m.group(2), m.group(3)))
    ins = flow(insns)
    for k, (a, op, args) in enumerate(insns):
        _, note = step(ins.get(k, {}), op, args)
        print("%s %-8s %-30s %s" % ("+%03x" % (a - start), op, args, ("; " + note) if note else ""))
    cites = subprocess.run(["grep", "-rn", r"\b%s\b\|%#x" % (fname[start], start), REPO + "/crates", "--include=*.rs"],
                           capture_output=True, text=True).stdout.splitlines()
    print("# port citations: %d" % len(cites))
    for c in cites[:12]:
        print("#  " + c.replace(REPO + "/", "")[:200])


if __name__ == "__main__":
    main()
