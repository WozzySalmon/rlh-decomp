"""mcmp.py [--strict] OBJ NAME ADDR N: compare NAME in OBJ with the N target instructions at ADDR.
Unlike scripts/cmp.py it keeps the object's trailing nops (the jr ra delay slot) up to the symbol's size,
and requires every one of the N target words to be equal (relocated fields masked). Prints MATCH or the diff.

One known assembler difference is tolerated unless --strict is given: our assembler (as 2.9-ee-991111) puts a
hazard nop after `mtc1 rt,$fN` when the next instruction uses only $fN's partner register ($fN^1); the game's
assembler doesn't (248 such places in the game have no nop, 12 have one; README "Assembler nops"). When the strict
compare fails, those nops are dropped from ours (branch offsets that span them adjusted) and the compare is retried."""
import bisect, os, re, struct, subprocess, sys
args = [a for a in sys.argv[1:] if a != "--strict"]
strict = len(args) != len(sys.argv) - 1
obj, name, addr, n = args[0], args[1], int(args[2], 16), int(args[3])
elf = os.environ["RLH_ELF"]
def run(*a): return subprocess.run(a, capture_output=True, check=True).stdout
syms = run("mips-linux-gnu-nm", "-S", "--defined-only", obj).decode()
start = size = None
for l in syms.splitlines():
    p = l.split()
    if len(p) == 4 and p[3] == name: start, size = int(p[0], 16), int(p[1], 16)
if start is None: sys.exit("symbol not found")
raw = run("mips-linux-gnu-objcopy", "-O", "binary", "-j", ".text", obj, "/dev/stdout")
ours = list(struct.unpack("<%dI" % (size // 4), raw[start:start + size]))
relocs = {}
for l in run("mips-linux-gnu-objdump", "-r", "-j", ".text", obj).decode().splitlines():
    m = re.match(r"^([0-9a-f]{8}) (R_MIPS_\w+)", l)
    if m and start <= int(m.group(1), 16) < start + size: relocs[(int(m.group(1), 16) - start) // 4] = m.group(2)
MASK = {"R_MIPS_26": 0xFC000000, "R_MIPS_HI16": 0xFFFF0000, "R_MIPS_LO16": 0xFFFF0000, "R_MIPS_GPREL16": 0xFFFF0000, "R_MIPS_LITERAL": 0xFFFF0000}
# target words straight from the ELF's .text
hdr = run("mips-linux-gnu-objdump", "-h", elf).decode()
m = re.search(r"\.text\s+([0-9a-f]+)\s+([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)", hdr)
tsize, tvma, toff = int(m.group(1), 16), int(m.group(2), 16), int(m.group(3), 16)
with open(elf, "rb") as f:
    f.seek(toff + addr - tvma); target = list(struct.unpack("<%dI" % n, f.read(4 * n)))

def is_jump(w): return (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 0x3F) in (8, 9))
def branch_offset(w):
    """The signed word offset of a conditional branch (beq..bgtzl, bltz..bgezall, bc0/bc1/bc2), else None."""
    op = w >> 26
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 1 and (w >> 16) & 31 in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) \
            or (op in (0x10, 0x11, 0x12) and (w >> 21) & 31 == 8):
        o = w & 0xFFFF; return o - 0x10000 if o & 0x8000 else o
    return None
def fp_regs(w):
    """The FPRs an instruction names, or None when this decoder doesn't know the instruction's operands."""
    op, rs, ft, fs, fd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
    if op in (0x31, 0x39): return {ft}                         # lwc1, swc1
    if op != 0x11: return set()                                # not a COP1 instruction
    if rs in (0, 4): return {fs}                               # mfc1, mtc1
    if rs in (2, 6, 8): return set()                           # cfc1, ctc1 (control registers), bc1
    if rs == 0x10:                                             # .s
        if fn in (0, 1, 2, 3, 0x16, 0x1c, 0x1d, 0x28, 0x29): return {fd, fs, ft}   # add sub mul div rsqrt madd msub max min
        if fn in (4, 5, 6, 7, 0x24): return {fd, fs}           # sqrt abs mov neg cvt.w.s
        if fn in (0x18, 0x19, 0x1a, 0x1e, 0x1f) or fn >= 0x30: return {fs, ft}     # adda suba mula madda msuba, c.cond
    if rs == 0x14 and fn == 0x20: return {fd, fs}              # cvt.s.w
    return None
def partner_nops(ws):
    """Indices of nops our assembler put after mtc1 $fN where the next instruction uses $fN^1 but not $fN."""
    r = []
    for i in range(1, len(ws) - 1):
        p = ws[i - 1]
        if ws[i] != 0 or p >> 26 != 0x11 or (p >> 21) & 31 != 4: continue
        if i >= 2 and (is_jump(ws[i - 2]) or branch_offset(ws[i - 2]) is not None): continue   # mtc1 in a delay slot
        f, regs = (p >> 11) & 31, fp_regs(ws[i + 1])
        if regs is not None and f ^ 1 in regs and f not in regs: r.append(i)
    return r
def drop(ws, rel, gone):
    """ws without the words at indices gone; branch offsets re-aimed, relocation indices moved."""
    keep = [i for i in range(len(ws)) if i not in gone]
    new = {old: k for k, old in enumerate(keep)}
    out = []
    for old in keep:
        w, o = ws[old], branch_offset(ws[old])
        if o is not None:
            t = bisect.bisect_left(keep, old + 1 + o)          # a target on a dropped word lands on the next kept one
            w = (w & 0xFFFF0000) | ((t - new[old] - 1) & 0xFFFF)
        out.append(w)
    return out, {new[i]: v for i, v in rel.items() if i in new}

def compare(ours, relocs, target, n):
    ours, target = list(ours), list(target)
    # a zero word right after a jump is that jump's delay slot (code); only a zero after a delay slot is padding
    def padded(ws): return len(ws) >= 2 and ws[-1] == 0 and not is_jump(ws[-2])
    # our object may pad past the target's end with alignment nops: drop only padding beyond N
    while len(ours) > n and padded(ours): ours.pop()
    # the target's own count can include the 8-byte alignment nop after a tail jump: not code
    if len(ours) == n - 1 and padded(target): n -= 1; target = target[:n]
    mask = lambda i: MASK.get(relocs.get(i), 0xFFFFFFFF)
    bad = [i for i in range(max(n, len(ours))) if i >= len(ours) or i >= n or (ours[i] & mask(i)) != (target[i] & mask(i))]
    return bad, len(ours), n

bad, lo, lt = compare(ours, relocs, target, n)
if not bad: print("MATCH (%d of %d words)" % (lt, lt)); sys.exit(0)
gone = [] if strict else partner_nops(ours)
if gone:
    bad2, lo2, lt2 = compare(*drop(ours, relocs, set(gone)), target, n)
    if not bad2:
        print("MATCH (%d of %d words) except %d assembler nop(s) after mtc1, next instruction on the partner register, "
              "at ours %s (--strict: %d differ)" % (lt2, lt2, len(gone), ", ".join("+%#x" % (4 * i) for i in gone), len(bad)))
        sys.exit(0)
print("NO MATCH: %d word(s) differ (ours %d, target %d), first at +%#x" % (len(bad), lo, lt, 4 * bad[0])); sys.exit(1)
