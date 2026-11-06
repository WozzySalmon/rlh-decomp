"""field.py OFFSET [sw|lw|sh|lh|sb|lb|swc1|lwc1 ...]: game-code instructions with that immediate offset, by function."""
import json, struct, sys, bisect, collections
from paths import REPO, ELF
elf = open(ELF, "rb").read()
sym = json.load(open(REPO + "/local-reference/ghidra-symbols.json"))
fs = sorted(sym["functions"]); addrs = [a for a, _ in fs]
OPS = {"lb":0x20,"lh":0x21,"lw":0x23,"lbu":0x24,"lhu":0x25,"sb":0x28,"sh":0x29,"sw":0x2b,"lwc1":0x31,"swc1":0x39,"ld":0x37,"sd":0x3f,"lq":0x1e,"sq":0x1f,"addiu":0x09}
off = int(sys.argv[1], 0)
want = sys.argv[2:] or ["sw", "sh", "sb", "swc1"]
codes = {OPS[o]: o for o in want}
phoff = struct.unpack_from("<I", elf, 0x1c)[0]
p = [struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(struct.unpack_from("<H", elf, 0x2c)[0])]
seg = [s for s in p if s[0] == 1][0]
fo, va = seg[1], seg[2]
hits = collections.defaultdict(list)
for a in range(0x100008, 0x1eb748, 4):
    w = struct.unpack_from("<I", elf, fo + a - va)[0]
    if (w >> 26) in codes and (w & 0xffff) == (off & 0xffff) and ((w >> 21) & 31) not in (28, 29):
        i = bisect.bisect_right(addrs, a) - 1
        hits[fs[i][1]].append("%s@%#x" % (codes[w >> 26], a))
for n, l in sorted(hits.items()):
    print(n, " ".join(l))
