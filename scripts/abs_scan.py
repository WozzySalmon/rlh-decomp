"""abs_scan.py [--apply]: header globals declared AT(...) that the game never reaches gp-relative (2026-11-12).

A global within gp's reach (gp 0x416f70, -32768..32767) that a header declares with AT(...) is compiled
gp-relative in the match build when GCC thinks it small (-G8: 8 bytes or less, or an array of unknown size it
can't size), but if the game builds its address with lui/addiu everywhere it should be AT_ABS(...) (include/rlh.h).
Three batches found one each by hand (water_no_hit_value, journal_heading_colour, keypad_text_colour); this lists
them all. A candidate is a global with no gp-relative load, store or addiu of any byte in [addr, addr + 8) in the
game's code, and at least one lui of its %hi in the game's code (so it is reached at all).

With --apply, rewrites AT( to AT_ABS( on those lines; the gate (match_check over every verdict file) then says
whether any match changed, which it shouldn't: in the normal build AT and AT_ABS expand alike.
"""
import glob, os, re, struct, sys
from paths import ELF

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # this repository (paths.REPO is the port's)

GP = 0x416f70
elf = open(ELF, "rb").read()
phoff = struct.unpack_from("<I", elf, 0x1c)[0]
seg = [s for s in (struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(struct.unpack_from("<H", elf, 0x2c)[0]))
       if s[0] == 1][0]
GP_OPS = {0x23, 0x2b, 0x31, 0x39, 0x21, 0x29, 0x20, 0x28, 0x24, 0x25, 0x37, 0x3f, 0x1a, 0x1b, 9, 0x1e, 0x1f}
gp_offsets, lui_his = set(), set()
for a in range(0x100008, 0x29c1ac, 4):
    w = struct.unpack_from("<I", elf, seg[1] + a - seg[2])[0]
    op = w >> 26
    if (w >> 21) & 31 == 28 and op in GP_OPS:
        gp_offsets.add((GP + (w & 0xffff) - (0x10000 if w & 0x8000 else 0)) & 0xffffffff)
    elif op == 0xf:
        lui_his.add(w & 0xffff)

line_re = re.compile(r"\bAT\((0x[0-9a-fA-F]+)\)")
found = []
for path in sorted(glob.glob(REPO + "/include/*.h")):
    for n, line in enumerate(open(path), 1):
        m = line_re.search(line)
        if not m or not line.lstrip().startswith("extern"):
            continue
        addr = int(m.group(1), 16)
        if not (GP - 0x8000 <= addr < GP + 0x8000):
            continue
        if any(addr + k in gp_offsets for k in range(8)):
            continue
        hi = ((addr + 0x8000) >> 16) & 0xffff
        if hi not in lui_his:
            continue
        found.append((path, n, addr, line.strip()))

for path, n, addr, text in found:
    print(f"{path[len(REPO) + 1:]}:{n}: {addr:#x}: {text[:110]}")
print(f"{len(found)} AT globals the game never reaches gp-relative")
if "--apply" in sys.argv:
    for path in sorted({f[0] for f in found}):
        lines = open(path).readlines()
        for p, n, addr, _ in found:
            if p == path:
                lines[n - 1] = lines[n - 1].replace(f"AT({addr:#x})", f"AT_ABS({addr:#x})", 1) \
                    if f"AT({addr:#x})" in lines[n - 1] else line_re.sub(lambda m: f"AT_ABS({m.group(1)})", lines[n - 1], 1)
        open(path, "w").writelines(lines)
    print("applied")
