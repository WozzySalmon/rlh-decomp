"""mcmp.py OBJ NAME ADDR N: strict compare of NAME in OBJ with the N target instructions at ADDR.
Unlike scripts/cmp.py it keeps the object's trailing nops (the jr ra delay slot) up to the symbol's size,
and requires every one of the N target words to be equal (relocated fields masked). Prints MATCH or the diff."""
import os, re, struct, subprocess, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "scripts"))
obj, name, addr, n = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4])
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
# a zero word right after a jump is that jump's delay slot (code); only a zero after a delay slot is padding
def is_jump(w): return (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 0x3F) in (8, 9))
def padded(ws): return len(ws) >= 2 and ws[-1] == 0 and not is_jump(ws[-2])
# our object may pad past the target's end with alignment nops: drop only padding beyond N
while len(ours) > n and padded(ours): ours.pop()
# the target's own count can include the 8-byte alignment nop after a tail jump: not code
if len(ours) == n - 1 and padded(target): n -= 1; target = target[:n]
bad = [i for i in range(max(n, len(ours))) if i >= len(ours) or i >= n or (ours[i] & MASK.get(relocs.get(i), 0xFFFFFFFF)) != (target[i] & MASK.get(relocs.get(i), 0xFFFFFFFF))]
if not bad: print("MATCH (%d of %d words)" % (n, n)); sys.exit(0)
print("NO MATCH: %d word(s) differ (ours %d, target %d), first at +%#x" % (len(bad), len(ours), n, 4 * bad[0])); sys.exit(1)
