"""void_scan.py: game functions the headers declare as returning a value that no caller reads (2026-11-12).

GCC 2.9 makes a call that ends a function a jump (`j`, a sibling call) only when nothing is done with its result,
and the replay-match helpers found several functions declared `int` whose original is void: every caller ignores
v0, and the function's own last call is a `j`. This lists, for each function a header declares with a non-void
return, how its call sites in the original treat v0 after the call:

    dead     v0 is written (or another call clobbers it) before anything reads it
    read     an instruction reads v0 before it is written
    unknown  a branch, a jump or a return comes first (the result may flow on)

A function with dead sites and no read site is a candidate for `void`; its own file (match_check.py) and the gate
decide. Prints: name, address, dead/read/unknown counts, the header line. `--all` prints every function, not only
the candidates.
"""
import bisect
import glob
import json
import re
import struct
import sys

from paths import ELF, REPO

GAME_END = 0x1EB748   # the game's own code ends here (the libraries after it)


def segments(elf):
    phoff = struct.unpack_from("<I", elf, 0x1c)[0]
    n = struct.unpack_from("<H", elf, 0x2c)[0]
    return [s for s in (struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(n)) if s[0] == 1]


def word_at(elf, segs, a):
    for s in segs:
        if s[2] <= a < s[2] + s[4]:
            return struct.unpack_from("<I", elf, s[1] + a - s[2])[0]
    return None


def effect(w):
    """(reads v0, writes v0, ends the straight line) for one instruction word."""
    op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
    funct = w & 63
    if w == 0:
        return False, False, False
    if op == 0:                                   # SPECIAL
        if funct in (8, 9):                       # jr, jalr
            return rs == 2, False, True
        if funct in (0, 2, 3, 0x38, 0x3a, 0x3b, 0x3c, 0x3e, 0x3f):   # shifts by an immediate: rt in, rd out
            return rt == 2, rd == 2, False
        if funct in (0x10, 0x12):                 # mfhi, mflo
            return False, rd == 2, False
        if funct in (0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f):   # mult, div (and the 64-bit ones)
            return rs == 2 or rt == 2, rd == 2, False
        return rs == 2 or rt == 2, rd == 2, False
    if op == 1:                                   # REGIMM branches
        return rs == 2, False, True
    if op in (2, 3):                              # j, jal
        return False, op == 3, True
    if op in (4, 5, 0x14, 0x15):                  # beq, bne, beql, bnel
        return rs == 2 or rt == 2, False, True
    if op in (6, 7, 0x16, 0x17):                  # blez, bgtz (likely too)
        return rs == 2, False, True
    if op == 0x11:                                # COP1
        if rs == 0:                               # mfc1
            return False, rt == 2, False
        if rs == 4:                               # mtc1
            return rt == 2, False, False
        if rs == 8:                               # bc1
            return False, False, True
        return False, False, False
    if op in (0x22, 0x26):                        # lwl, lwr: rt in and out
        return rs == 2 or rt == 2, rt == 2, False
    if op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x1a, 0x1b, 0x1e, 0x37, 0x31, 0x35, 0x36):   # loads (and lwc1, ldc1...)
        return rs == 2, rt == 2 and op not in (0x31, 0x35, 0x36), False
    if op in (0x28, 0x29, 0x2b, 0x2c, 0x2d, 0x2a, 0x2e, 0x1f, 0x3f, 0x39, 0x3d, 0x3e):   # stores
        return rs == 2 or rt == 2, False, False
    if op in (0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x18, 0x19):   # immediates: rs in, rt out
        return rs == 2, rt == 2, False
    if op == 0x0f:                                # lui
        return False, rt == 2, False
    if op == 0x1c:                                # MMI
        return rs == 2 or rt == 2, rd == 2, False
    return rs == 2 or rt == 2, False, False       # anything else: count a use, to be safe


def site(elf, segs, a):
    """How the code after the call at `a` (its delay slot is a + 4) treats v0."""
    for k in range(2, 40):
        w = word_at(elf, segs, a + 4 * k)
        if w is None:
            return "unknown"
        reads, writes, ends = effect(w)
        if reads:
            return "read"
        if writes:
            return "dead"
        if ends:
            if w >> 26 == 3:                      # another jal: its delay slot runs first, then v0 is the callee's
                d = word_at(elf, segs, a + 4 * k + 4)
                return "read" if effect(d)[0] else "dead"
            return "unknown"
    return "unknown"


def main():
    elf = open(ELF, "rb").read()
    segs = segments(elf)
    funcs = {n: a for a, n in json.load(open(REPO + "/local-reference/ghidra-symbols.json"))["functions"]}
    decl = {}
    for p in sorted(glob.glob("include/*.h")):
        for line in open(p):
            m = re.match(r"\s*((?:extern\s+)?(?:const\s+|unsigned\s+|signed\s+|struct\s+)*\w+[\s\*]+)(\w+)\s*\(", line)
            if m and m.group(2) in funcs and ";" in line and not re.match(r"\s*(extern\s+)?(void|float|double)\s", m.group(1)) \
                    and "typedef" not in line:
                decl[m.group(2)] = (p, line.strip())
    targets = {funcs[n]: n for n in decl}
    sites = {n: {"dead": 0, "read": 0, "unknown": 0} for n in decl}
    for s in segs:
        for o in range(0, s[4] - 3, 4):
            a = s[2] + o
            if not 0x100000 <= a < GAME_END:
                continue
            w = struct.unpack_from("<I", elf, s[1] + o)[0]
            if w >> 26 == 3:
                t = (w & 0x03FFFFFF) << 2
                if t in targets:
                    sites[targets[t]][site(elf, segs, a)] += 1
    starts = sorted(funcs.values())
    for n in sorted(decl, key=lambda n: funcs[n]):
        if funcs[n] >= GAME_END:          # the libraries: a kernel call returns in v0 with no write this sees
            continue
        c = sites[n]
        if "--all" in sys.argv or (c["dead"] and not c["read"]):
            print(f"{n}\t{funcs[n]:#x}\t{c['dead']}/{c['read']}/{c['unknown']}\t{sets_v0(elf, segs, funcs[n], starts)}"
                  f"\t{decl[n][0]}: {decl[n][1][:100]}")


def sets_v0(elf, segs, start, starts):
    """'sets v0' when the function's own code writes v0 (a call's result doesn't count), else 'never'."""
    i = bisect.bisect_right(starts, start)
    end = starts[i] if i < len(starts) else start + 4
    for a in range(start, end, 4):
        w = word_at(elf, segs, a)
        if w is not None and w >> 26 != 3 and effect(w)[1]:
            return "sets v0"
    return "never"


if __name__ == "__main__":
    main()
