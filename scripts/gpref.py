"""gpref.py ADDR: game-code loads/stores of a gp-relative global (gp 0x416f70)."""
import json, struct, sys, bisect
from paths import REPO, ELF
elf = open(ELF, "rb").read()
fs = sorted(json.load(open(REPO + "/local-reference/ghidra-symbols.json"))["functions"]); addrs = [a for a, _ in fs]
target = int(sys.argv[1], 0); off = (target - 0x416f70) & 0xffff
phoff = struct.unpack_from("<I", elf, 0x1c)[0]
seg = [s for s in (struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(struct.unpack_from("<H", elf, 0x2c)[0])) if s[0] == 1][0]
N = {0x23: "lw", 0x2b: "sw", 0x31: "lwc1", 0x39: "swc1", 0x21: "lh", 0x29: "sh", 0x20: "lb", 0x28: "sb", 0x24: "lbu", 0x25: "lhu", 9: "addiu"}
for a in range(0x100008, 0x29c1ac, 4):
    w = struct.unpack_from("<I", elf, seg[1] + a - seg[2])[0]
    if (w >> 21) & 31 == 28 and (w & 0xffff) == off and (w >> 26) in N:
        i = bisect.bisect_right(addrs, a) - 1
        print("%#x %s %s+%#x" % (a, N[w >> 26], fs[i][1], a - fs[i][0]))
