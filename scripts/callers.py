"""callers.py ADDR: jal/j sites calling ADDR, and words in the ELF equal to ADDR (pointers)."""
import json, struct, sys, bisect
from paths import REPO, ELF
elf = open(ELF, "rb").read()
fs = sorted(json.load(open(REPO + "/local-reference/ghidra-symbols.json"))["functions"]); addrs = [a for a, _ in fs]
t = int(sys.argv[1], 0)
phoff = struct.unpack_from("<I", elf, 0x1c)[0]
segs = [s for s in (struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(struct.unpack_from("<H", elf, 0x2c)[0])) if s[0] == 1]
for s in segs:
    for o in range(0, s[4] - 3, 4):
        w = struct.unpack_from("<I", elf, s[1] + o)[0]
        a = s[2] + o
        if w in ((3 << 26) | (t >> 2), (2 << 26) | (t >> 2)) or w == t:
            i = bisect.bisect_right(addrs, a) - 1
            kind = "word" if w == t else ("jal" if w >> 26 == 3 else "j")
            print("%#x %s %s" % (a, kind, fs[i][1] if i >= 0 else "?"))
