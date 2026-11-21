"""own_fix.py [--apply] SRC.c [SRC.c ...]: the globals a file's original code reaches gp-relative (2026-11-12).

The original reaches its own file's small data with one gp-relative instruction (`lw v0,-29908(gp)`); our headers
declare most globals with AT(...), which the match build reaches with two (`lui` + `%lo`). A file whose original
does that declares the global itself, `OWN(address, declaration)` (include/rlh.h). The replay-match helpers found
these one at a time (39 of the first 56 batches); this finds them from the original's words.

For each function defined in the file it lists the gp-relative loads, stores and `addiu`s of its original, leaving
out those in a branch's delay slot (a global reached gp-relative only there is another file's: AGENTS.md), and the
OWN line each global needs, its declaration copied from the header that names its address. Without --apply it only
prints. With --apply it adds the missing lines to the file (after its #includes) and keeps the change only if
match_check.py then says MATCH, or, for a file with an UNCHECKED verdict, fewer words differ; otherwise the file is
put back. A file with no verdict (replay-checked) is kept only on MATCH, as the gate wants.
"""
import glob
import json
import re
import struct
import subprocess
import sys
import os

from paths import ELF, REPO

GP = 0x416F70
HERE = os.path.dirname(os.path.abspath(__file__))
KINDS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39, 0x37, 0x3F, 0x09}   # loads, stores, addiu


def segments(elf):
    phoff = struct.unpack_from("<I", elf, 0x1c)[0]
    n = struct.unpack_from("<H", elf, 0x2c)[0]
    return [s for s in (struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(n)) if s[0] == 1]


def word_at(elf, segs, a):
    for s in segs:
        if s[2] <= a < s[2] + s[4]:
            return struct.unpack_from("<I", elf, s[1] + a - s[2])[0]
    return None


def is_branch(w):
    op = w >> 26
    return (op in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 0 and (w & 63) in (8, 9))
            or (op == 0x11 and (w >> 21 & 31) == 8))


def gp_refs(elf, segs, start, end):
    """{address: [(instruction address, in a delay slot)]} of the gp-relative references in [start, end)."""
    refs, prev = {}, 0
    for a in range(start, end, 4):
        w = word_at(elf, segs, a) or 0
        if w >> 26 in KINDS and (w >> 21 & 31) == 28:
            off = w & 0xFFFF
            off -= 0x10000 if off & 0x8000 else 0
            refs.setdefault((GP + off) & 0xFFFFFFFF, []).append((a, is_branch(prev)))
        prev = w
    return refs


def declarations():
    """{address: declaration without extern/AT} from the headers, and {name: address} for the export's names."""
    out = {}
    for p in sorted(glob.glob("include/*.h")):
        for line in open(p):
            m = re.match(r"\s*extern\s+(.+?)\s+AT(?:_ABS)?\((0x[0-9a-fA-F]+)\)\s*;", line)
            if m:
                out.setdefault(int(m.group(2), 16), m.group(1).strip())
    return out


def named_declarations(data_names):
    """{address: declaration} for globals the export names (headers declare them without AT)."""
    out = {}
    for p in sorted(glob.glob("include/*.h")):
        for line in open(p):
            m = re.match(r"\s*extern\s+([^;()]+?\b(\w+)(\[[^\]]*\])?)\s*;", line)
            if m and m.group(2) in data_names:
                out.setdefault(data_names[m.group(2)], m.group(1).strip())
    return out


def defined_functions(src, funcs):
    text = open(src).read()
    names = set(re.findall(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{", text, re.M | re.S))
    return [n for n in names if n in funcs]


def own_lines(src, funcs, ends, elf, segs, decl):
    text = open(src).read()
    have = {int(a, 16) for a in re.findall(r"^OWN\((0x[0-9a-fA-F]+)", text, re.M)}
    want, notes = [], []
    for n in sorted(defined_functions(src, funcs)):
        for addr, uses in sorted(gp_refs(elf, segs, funcs[n], ends[n]).items()):
            if all(slot for _, slot in uses):
                notes.append(f"{n}: {addr:#x} only in delay slots (another file's: a plain AT)")
                continue
            if addr in have or any(addr == a for a, _ in want):
                continue
            if addr not in decl:
                notes.append(f"{n}: {addr:#x} has no declaration in include/ (name it there first)")
                continue
            want.append((addr, decl[addr]))
    return want, notes


def verdict_of(src):
    first = open(src).readline()
    return "MATCH" if "byte for byte" in first else ("UNCHECKED" if "UNCHECKED" in first else "none")


def match(files):
    r = subprocess.run([sys.executable, os.path.join(HERE, "match_check.py"), "-j", "20"] + files,
                       capture_output=True, text=True)
    out = {}
    for line in r.stdout.splitlines():
        m = re.match(r"(src/\S+\.c): (\w+): (MATCH|NO MATCH|BROKEN|WRONG ADDRESS|UNCHECKED ADDRESS)(?: \((\d+) word)?", line)
        if m:
            out.setdefault(m.group(1), []).append((m.group(3), int(m.group(4) or 0)))
        m = re.match(r"(src/\S+\.c): (BROKEN)", line)
        if m:
            out.setdefault(m.group(1), []).append(("BROKEN", 0))
    return out


def score(results):
    """(all MATCH, words differing in total; BROKEN is worst)."""
    if not results or any(v == "BROKEN" for v, _ in results):
        return False, 10 ** 9
    return all(v == "MATCH" for v, _ in results), sum(w for _, w in results)


def insert(text, lines):
    """Text with the OWN lines added after the last #include (or after the first comment)."""
    block = "".join(f"OWN({a:#x}, {d});   /* reached gp-relative in the original (own_fix.py) */\n" for a, d in lines)
    idx = [m.end() for m in re.finditer(r"^#include[^\n]*\n", text, re.M)]
    at = idx[-1] if idx else text.index("*/") + 3
    return text[:at] + block + text[at:]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    apply = "--apply" in sys.argv
    elf = open(ELF, "rb").read()
    segs = segments(elf)
    sym = json.load(open(REPO + "/local-reference/ghidra-symbols.json"))
    funcs = {n: a for a, n in sym["functions"]}
    starts = sorted(set(funcs.values()))
    ends = {n: next((s for s in starts if s > a), a + 4) for n, a in funcs.items()}
    data_names = {d[-1]: d[0] for d in sym.get("data", [])}
    decl = named_declarations(data_names)
    decl.update(declarations())
    plans = {}
    for src in args:
        want, notes = own_lines(src, funcs, ends, elf, segs, decl)
        for note in notes:
            print(f"{src}: {note}")
        if want:
            plans[src] = want
            for a, d in want:
                print(f"{src}: OWN({a:#x}, {d});")
    if not apply or not plans:
        return 0
    files = sorted(plans)
    before = match(files)
    saved = {f: open(f).read() for f in files}
    for f in files:
        open(f, "w").write(insert(saved[f], plans[f]))
    after = match(files)
    kept = 0
    for f in files:
        (m0, w0), (m1, w1) = score(before.get(f)), score(after.get(f))
        v = verdict_of(f)
        good = m1 and not m0 or (v == "UNCHECKED" and not m0 and w1 < w0)
        if good:
            kept += 1
            print(f"KEPT {f}: {'MATCH' if m1 else f'{w0} -> {w1} words differ'}")
        else:
            open(f, "w").write(saved[f])
    print(f"{kept} of {len(files)} files kept")
    return 0


if __name__ == "__main__":
    sys.exit(main())
