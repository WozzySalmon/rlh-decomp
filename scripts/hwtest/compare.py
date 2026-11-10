"""Runs the float test's kernel (kernel.c, built into rlhfpu.elf) in the R5900
interpreter and compares its results with a real PS2's.

    python3 compare.py [RESULTS.BIN] [--examples N]

Without a file it prints each section's checksum, the same ones the PS2
shows on screen (main.c), so a run can be checked by reading them off the
TV. With the PS2's RESULTS.BIN it lists each section's mismatches, with
the operands and both results.
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
import port   # noqa: E402  (where the port's interpreter is)
sys.path.insert(0, port.R5900)
from r5900 import R5900, val   # noqa: E402

OUT = 0x01800000
IN = 0x01880000
ELF = os.path.join(HERE, "rlhfpu.elf")


def fnv(words):
    h = 2166136261
    for w in words:
        h = ((h ^ w) * 16777619) & 0xFFFFFFFF
    return h


def sections(words):
    """(tag, n, result words per case, operand words per case, results)."""
    if words[0] != struct.unpack("<I", b"RLHF")[0]:
        raise ValueError("not the float test's results")
    p, out = 3, []
    for _ in range(words[2]):
        tag, n, rw, iw = words[p:p + 4]
        out.append((struct.pack("<I", tag).decode(), n, rw, iw, words[p + 4:p + 4 + n * rw]))
        p += 4 + n * rw
    return out


def kernel_address():
    data = open(ELF, "rb").read()
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x2E)
    heads = [struct.unpack_from("<10I", data, shoff + k * shentsize) for k in range(shnum)]
    for h in heads:
        if h[1] == 2:   # SHT_SYMTAB
            strtab = heads[h[6]]
            for off in range(h[4], h[4] + h[5], 16):
                name, value = struct.unpack_from("<II", data, off)
                start = strtab[4] + name
                if data[start:data.index(b"\0", start)] == b"kernel":
                    return value
    raise ValueError("no kernel symbol in rlhfpu.elf")


def run():
    m = R5900(ELF, boot=False)
    m.call(kernel_address(), regs={"a0": OUT, "a1": IN}, max_steps=500_000_000)
    n = m.r[2] & 0xFFFFFFFF
    words = list(struct.unpack_from(f"<{n}I", m.mem, OUT))
    inputs, p = [], IN
    for tag, cases, rw, iw, _ in sections(words):
        inputs.append(struct.unpack_from(f"<{cases * iw}I", m.mem, p))
        p += cases * iw * 4
    return words, inputs


def show(u):
    return f"{u:08x} ({val(u):.9g})"


def main():
    args = sys.argv[1:]
    examples = 5
    if "--examples" in args:
        k = args.index("--examples")
        examples = int(args[k + 1])
        del args[k:k + 2]
    words, inputs = run()
    mine = sections(words)
    print(f"interpreter: version {words[1]}, {len(mine)} sections, {len(words) * 4} bytes, all {fnv(words):08x}")
    if not args:
        for tag, n, rw, iw, res in mine:
            print(f"  {tag} {fnv(res):08x}")
        return 0
    data = open(args[0], "rb").read()
    theirs = sections(list(struct.unpack(f"<{len(data) // 4}I", data[:len(data) // 4 * 4])))
    print(f"PS2:         all {fnv(struct.unpack(f'<{len(data) // 4}I', data)):08x}")
    bad = 0
    for (tag, n, rw, iw, res), (ttag, tn, _, _, tres), ins in zip(mine, theirs, inputs):
        if (tag, n) != (ttag, tn):
            print(f"{tag}: the PS2's section is {ttag} x {tn}: different versions of the test")
            return 2
        cases = [i for i in range(n) if res[i * rw:(i + 1) * rw] != tres[i * rw:(i + 1) * rw]]
        bad += len(cases)
        print(f"{tag}: {n - len(cases)} of {n} the same")
        for i in cases[:examples]:
            ops = ins[i * iw:(i + 1) * iw]
            if rw == 1:
                print(f"    in {', '.join(show(u) for u in ops)}: interpreter {show(res[i])}, PS2 {show(tres[i])}")
            else:
                print(f"    case {i}, in {' '.join(f'{u:08x}' for u in ops)}")
                for j in range(rw):
                    a, b = res[i * rw + j], tres[i * rw + j]
                    if a != b:
                        print(f"      word {j}: interpreter {show(a)}, PS2 {show(b)}")
    print("all the same" if not bad else f"{bad} cases differ")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
