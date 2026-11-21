"""Compare a function in a compiled .o against the same function in the PS2 ELF.

Usage: cmp.py ELF OBJ SYMBOL TARGET_ADDR [--show]
Relocated fields (hi16/lo16/gprel16/26-bit jumps) are masked before comparing,
so only the compiler's choices (registers, order, opcodes) are checked.
"""
import subprocess, sys, struct, re, os, tempfile

def elf_words(elf, addr, n):
    out = subprocess.run(["mips-linux-gnu-objdump", "-s", "--start-address=%#x" % addr,
                          "--stop-address=%#x" % (addr + 4 * n), "-j", ".text", elf],
                         capture_output=True, text=True, check=True).stdout
    data = b""
    for line in out.splitlines():
        m = re.match(r"^ ([0-9a-f]+) ((?:[0-9a-f]{8} ?){1,4})", line)
        if m:
            data += bytes.fromhex(m.group(2).replace(" ", ""))
    return list(struct.unpack("<%dI" % (len(data) // 4), data))[:n]

def obj_func(obj, sym):
    syms = subprocess.run(["mips-linux-gnu-nm", "-S", "--defined-only", obj],
                          capture_output=True, text=True, check=True).stdout
    for line in syms.splitlines():
        p = line.split()
        if len(p) == 4 and p[3] == sym:
            start, size = int(p[0], 16), int(p[1], 16)
            break
    else:
        sys.exit("symbol %s not found" % sym)
    with tempfile.TemporaryDirectory() as tmp:   # not /dev/stdout: objcopy can replace it with a file (2026-11-09)
        out = os.path.join(tmp, "text.bin")
        subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".text", obj, out], capture_output=True, check=True)
        raw = open(out, "rb").read()
    words = list(struct.unpack("<%dI" % (size // 4), raw[start:start + size]))
    rel = subprocess.run(["mips-linux-gnu-objdump", "-r", "-j", ".text", obj],
                         capture_output=True, text=True, check=True).stdout
    relocs = {}
    for line in rel.splitlines():
        m = re.match(r"^([0-9a-f]{8}) (R_MIPS_\w+)", line)
        if m:
            off = int(m.group(1), 16)
            if start <= off < start + size:
                relocs[(off - start) // 4] = m.group(2)
    # drop trailing nop padding
    while words and words[-1] == 0 and len(words) - 1 not in relocs:
        words.pop()
    return words, relocs

MASK = {"R_MIPS_26": 0xFC000000, "R_MIPS_HI16": 0xFFFF0000, "R_MIPS_LO16": 0xFFFF0000,
        "R_MIPS_GPREL16": 0xFFFF0000, "R_MIPS_LITERAL": 0xFFFF0000}

def dis_all(words):
    import tempfile, os
    with tempfile.NamedTemporaryFile(delete=False) as f:
        f.write(struct.pack("<%dI" % len(words), *words)); name = f.name
    out = subprocess.run(["mips-linux-gnu-objdump", "-D", "-b", "binary", "-m", "mips:5900", "-EL",
                          "-M", "no-aliases", name], capture_output=True, text=True).stdout
    os.unlink(name)
    res = {}
    for line in out.splitlines():
        m = re.match(r"^\s+([0-9a-f]+):\t[0-9a-f]{8} \t(.*)$", line)
        if m:
            res[int(m.group(1), 16) // 4] = m.group(2).replace("\t", " ")
    return [res.get(i, "?") for i in range(len(words))]

def main():
    elf, obj, sym, addr = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4], 16)
    show = "--show" in sys.argv
    words, relocs = obj_func(obj, sym)
    target = elf_words(elf, addr, len(words) + 8)
    tw = target[:len(words)]
    # target may be longer: trim to its own jr ra + delay slot if mismatch in length is suspected
    bad = 0
    od, td = dis_all(words), dis_all(tw)
    for i, w in enumerate(words):
        m = MASK.get(relocs.get(i), 0xFFFFFFFF)
        ok = i < len(tw) and (w & m) == (tw[i] & m)
        if not ok:
            bad += 1
        if show:
            print("%s %04x  ours %-40s target %s" % (" " if ok else "!", i * 4, od[i], td[i] if i < len(tw) else "-"))
    import difflib
    tlen = int(sys.argv[sys.argv.index("--len") + 1]) if "--len" in sys.argv else len(words)
    tw = target[:tlen] if tlen <= len(target) else elf_words(elf, addr, tlen)
    td = dis_all(tw)
    def norm(ws, ds, rel):
        # registers and opcodes kept; immediates, offsets and branch targets dropped
        return [re.sub(r"(0x[0-9a-f]+|-?\b\d+\b)", "#", d) for d in ds]
    a, b = norm(words, od, relocs), norm(tw, td, None)
    ratio = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
    if "--diff" in sys.argv:
        for line in difflib.unified_diff(a, b, "ours", "target", n=2, lineterm=""):
            print(line)
    print("%s: %d/%d instructions differ in place; similarity %.1f%% (ours %d, target %d)" % (sym, bad, len(words), 100 * ratio, len(words), tlen))
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
