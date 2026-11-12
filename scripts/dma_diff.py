"""dma_diff.py SRC.c --state CASE --update N: what the swapped code sent differently through the DMA (2026-11-12).

When `swap_check.py` says "the DMA sent other data this update" and names the first differing transfer, this
replays that case to that update with SRC.c swapped in, has the interpreter write that transfer's data from both
machines (the port's r5900: R5900_DMA_DUMP_DIR, R5900_DMA_DUMP_N), and prints the words that differ: where they are
(the RAM or the scratchpad, a chain's tag or its data) and the original's and the swapped values, as hex and as
floats. A packet word or a pointer the C builds differently shows here; then find which store wrote it.

    python3 scripts/dma_diff.py src/NAME.c --state RUN/NAME --update 185
    (the transfer is found from swap_check's own run; --transfer K names it, from the "first differing transfer")
"""
import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SPR_AT = 0x02212000
NAMES = "refe cnt next ref refs call ret end".split()


def run(src, state, updates, env):
    cmd = [sys.executable, os.path.join(HERE, "swap_check.py"), "--state", state, "--updates", str(updates),
           "--no-split", "--jobs", "1", src]
    return subprocess.run(cmd, capture_output=True, text=True, env=env).stdout


def spans(path):
    b = open(path, "rb").read()
    out, i = [], 0
    while i < len(b):
        at, q = struct.unpack_from("<QQ", b, i)
        i += 16
        out.append((at, q, b[i:i + 16 * q]))
        i += 16 * q
    return out


def excused(o, s):
    """Whether swap_check's DMA log hashes both words as 0 (its DMA_MASK_AT ranges, near enough: the game's code
    against the new code, or two stack addresses): a return address the game copied into a packet."""
    o, s = struct.unpack("<I", o)[0], struct.unpack("<I", s)[0]
    return (0x100000 <= o < 0x1EB748 and 0x02000000 <= s < 0x02100000) or \
        all(0x020F0000 <= v < 0x021F0100 for v in (o, s))


def where(at):
    return f"scratchpad 0x{0x70000000 + at - SPR_AT:x}" if SPR_AT <= at < SPR_AT + 0x4000 else f"RAM {at:#x}"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("--state", required=True)
    ap.add_argument("--update", type=int, required=True, help="the update swap_check said differs (from 0)")
    ap.add_argument("--transfer", type=int, help="the transfer's number (default: from swap_check's own run)")
    ap.add_argument("--words", type=int, default=24, help="differing words to print (default 24)")
    a = ap.parse_args()
    env = dict(os.environ)
    n = a.transfer
    if n is None:
        out = run(a.src, a.state, a.update + 1, env)
        m = re.search(r"first differing transfer: number (\d+)", out)
        if not m:
            sys.exit("swap_check found no differing transfer there:\n" + out[-2000:])
        n = int(m.group(1))
    with tempfile.TemporaryDirectory() as d:
        env.update(R5900_DMA_DUMP_DIR=d, R5900_DMA_DUMP_N=str(n))
        run(a.src, a.state, a.update + 1, env)
        try:
            orig, swap = spans(os.path.join(d, f"dma-{n}-orig.bin")), spans(os.path.join(d, f"dma-{n}-swap.bin"))
        except FileNotFoundError:
            sys.exit(f"transfer {n} wasn't reached (the interpreter must be the port's with the DMA log)")
    print(f"transfer {n}: {len(orig)} spans (original), {len(swap)} (swapped)")
    shown = 0
    for k, ((at, q, do), (bt, bq, ds)) in enumerate(zip(orig, swap)):
        kind = ""
        if q == 1 and k % 2 == 0 and len(orig) > 1:
            lo = struct.unpack_from("<Q", do, 0)[0]
            kind = f" (tag: {NAMES[lo >> 28 & 7]}, qwc {lo & 0xFFFF}, addr {lo >> 32:#x})"
        if (at, q) != (bt, bq):
            print(f"span {k}: original {where(at)} {q} quadwords, swapped {where(bt)} {bq}{kind}")
            shown += 1
            continue
        if do == ds:
            continue
        print(f"span {k}: {where(at)}, {q} quadwords{kind}")
        for i in range(0, len(do), 4):
            if do[i:i + 4] != ds[i:i + 4] and shown < a.words:
                fo, fs = struct.unpack_from("<f", do, i)[0], struct.unpack_from("<f", ds, i)[0]
                note = " (a return address or a stack address: not counted)" if excused(do[i:i + 4], ds[i:i + 4]) else ""
                print(f"  quad {i // 16} word {i % 16 // 4} ({where(at + i)}): original {do[i:i + 4][::-1].hex()} "
                      f"({fo:.9g}), swapped {ds[i:i + 4][::-1].hex()} ({fs:.9g}){note}")
                shown += 1
    if len(orig) != len(swap):
        print(f"the chains differ in length: {len(orig)} spans against {len(swap)}")
    if not shown:
        print("no word differs (the transfers' records differ in what the log hashed: the channel or the mode)")


if __name__ == "__main__":
    main()
