"""match_check.py [--strict] [--show] [-j N] SRC [SRC ...]: does each file's C compile to the original's code?

Builds each file in the match build (MATCH_BUILD=1, include/rlh.h: the game's own form of globals) and compares
every function it defines that the Ghidra export names with the original's instructions, word for word. Then it
checks every address the code uses, which the word compare masks: calls and other files' globals against the
names' addresses (the export, the headers' AT/AT_ABS, the file's OWN), the file's own globals against its
OWN(...) addresses, and the read-only data the code points at (strings, constants, jump tables) against the
original's bytes. Last, it links the normal build as swap_check.py does, so the file stays usable there.

A verdict line per function:
  MATCH                 every word equal and every address right
  MATCH except nops     the same once our assembler's nops after `mtc1 $fN` before an instruction on $fN^1 alone
                        are dropped (the game's assembler has none there: research/matching-trial/README.md,
                        "Assembler nops"); --strict: not tolerated
  NO MATCH              words differ: how many, ours' and the original's length, the first offset
  WRONG ADDRESS         the words match but an address doesn't: which, ours and the original's
  BROKEN                doesn't build or link, or breaks a rule (why)
Exit 0 when every function is a MATCH. --show: the per-instruction view (scripts/cmp.py) of each one that isn't.
"""
import bisect
import contextlib
import io
import multiprocessing
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import swap_check as sc  # noqa: E402

COVERAGE = os.path.join(ROOT, "research", "coverage-map.tsv")
MASK = {"R_MIPS_26": 0xFC000000, "R_MIPS_HI16": 0xFFFF0000, "R_MIPS_LO16": 0xFFFF0000,
        "R_MIPS_GPREL16": 0xFFFF0000, "R_MIPS_LITERAL": 0xFFFF0000}
READ_ONLY = (".rodata", ".rdata", ".lit4", ".lit8")
CONTENT = READ_ONLY + (".sdata", ".data")     # sections whose bytes are compared where the code points into them


def run(*a, env=None):
    return subprocess.run(a, capture_output=True, check=True, env=env).stdout


def sext16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


# ---- the original

class Original:
    def __init__(self, elf):
        self.data = sc.slurp(elf, True)
        self.sections = []           # (vma, size, file offset or None for nobits)
        for line in run("mips-linux-gnu-objdump", "-h", elf).decode().splitlines():
            m = re.match(r"\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)", line)
            if m:
                name, size, vma, off = m.group(1), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)
                self.sections.append((vma, size, None if name in (".bss", ".sbss") else off))

    def read(self, addr, n):
        for vma, size, off in self.sections:
            if vma <= addr and addr + n <= vma + size:
                return bytes(n) if off is None else self.data[off + addr - vma: off + addr - vma + n]
        return None

    def words(self, addr, n):
        b = self.read(addr, 4 * n)
        return list(struct.unpack("<%dI" % n, b)) if b else None


def instruction_counts():
    counts = {}
    with open(COVERAGE) as f:
        next(f)
        for line in f:
            p = line.split("\t")
            counts[int(p[0], 16)] = int(p[3])
    return counts


# ---- our object

class Obj:
    def __init__(self, path):
        self.path = path
        self.sections, self.bytes = {}, {}
        for line in run("mips-linux-gnu-objdump", "-h", path).decode().splitlines():
            m = re.match(r"\s*\d+\s+(\S+)\s+([0-9a-f]+)", line)
            if m:
                self.sections[m.group(1)] = int(m.group(2), 16)
        for s in self.sections:
            if s in (".text", ".data", ".sdata") + READ_ONLY:
                self.bytes[s] = run("mips-linux-gnu-objcopy", "-O", "binary", "-j", s, path, "/dev/stdout")
        # the assembler's gp0 (.reginfo's last word; not loaded, so objcopy -O binary leaves it out): a
        # gp-relative field holds the offset in its section minus gp0
        ri = b"".join(bytes.fromhex("".join(re.findall(r"^ [0-9a-f]+ ((?:[0-9a-f]{2,8} ?){1,4})", l)[0].split()))
                      for l in run("mips-linux-gnu-objdump", "-s", "-j", ".reginfo", path).decode().splitlines()
                      if re.match(r"^ [0-9a-f]+ [0-9a-f]", l)) if ".reginfo" in self.sections else b""
        self.gp0 = struct.unpack_from("<i", ri, 20)[0] if len(ri) >= 24 else 0
        self.symbols = []            # (section, value, size, name, global)
        for line in run("mips-linux-gnu-objdump", "-t", path).decode().splitlines():
            m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (.*)$", line)
            if m and m.group(5) and m.group(5) != m.group(3):
                self.symbols.append((m.group(3), int(m.group(1), 16), int(m.group(4), 16), m.group(5).strip(),
                                     m.group(2)[0] in "gu"))
        self.relocs = {}             # section: [(offset, type, symbol)]
        cur = None
        for line in run("mips-linux-gnu-objdump", "-r", path).decode().splitlines():
            m = re.match(r"RELOCATION RECORDS FOR \[(.*)\]", line)
            if m:
                cur = m.group(1); self.relocs[cur] = []; continue
            m = re.match(r"^([0-9a-f]{8}) (R_MIPS_\w+)\s+([^+\s]+)", line)
            if m and cur:
                self.relocs[cur].append((int(m.group(1), 16), m.group(2), m.group(3)))
        self.functions = sorted((v, z, n) for s, v, z, n, _ in self.symbols if s == ".text" and z)

    def text_words(self, start, size):
        return list(struct.unpack("<%dI" % (size // 4), self.bytes[".text"][start:start + size]))

    def local_at(self, section, off):
        """(name, value) of the file's own data symbol in SECTION that holds offset OFF."""
        best = None
        for s, v, z, n, _ in self.symbols:
            if s == section and v <= off < v + max(z, 1) and not n.startswith("$"):
                best = (n, v)
        return best


# ---- comparing words (research/matching-trial/README.md, "Assembler nops")

def is_jump(w):
    return (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 0x3F) in (8, 9))


def branch_offset(w):
    """The signed word offset of a conditional branch (beq..bgtzl, bltz..bgezall, bc0/bc1/bc2), else None."""
    op = w >> 26
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 1 and (w >> 16) & 31 in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) \
            or (op in (0x10, 0x11, 0x12) and (w >> 21) & 31 == 8):
        return sext16(w)
    return None


def fp_regs(w):
    """The FPRs an instruction names, or None when this decoder doesn't know its operands."""
    op, rs, ft, fs, fd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
    if op in (0x31, 0x39):
        return {ft}                                            # lwc1, swc1
    if op != 0x11:
        return set()
    if rs in (0, 4):
        return {fs}                                            # mfc1, mtc1
    if rs in (2, 6, 8):
        return set()                                           # cfc1, ctc1, bc1
    if rs == 0x10:
        if fn in (0, 1, 2, 3, 0x16, 0x1c, 0x1d, 0x28, 0x29):
            return {fd, fs, ft}                                # add sub mul div rsqrt madd msub max min
        if fn in (4, 5, 6, 7, 0x24):
            return {fd, fs}                                    # sqrt abs mov neg cvt.w.s
        if fn in (0x18, 0x19, 0x1a, 0x1e, 0x1f) or fn >= 0x30:
            return {fs, ft}                                    # adda suba mula madda msuba, c.cond
    if rs == 0x14 and fn == 0x20:
        return {fd, fs}                                        # cvt.s.w
    return None


def partner_nops(ws):
    """Indices of the nops our assembler put after mtc1 $fN where the next instruction uses $fN^1, not $fN."""
    r = []
    for i in range(1, len(ws) - 1):
        p = ws[i - 1]
        if ws[i] != 0 or p >> 26 != 0x11 or (p >> 21) & 31 != 4:
            continue
        if i >= 2 and (is_jump(ws[i - 2]) or branch_offset(ws[i - 2]) is not None):
            continue                                           # the mtc1 is in a delay slot
        f, regs = (p >> 11) & 31, fp_regs(ws[i + 1])
        if regs is not None and f ^ 1 in regs and f not in regs:
            r.append(i)
    return r


def drop(ws, gone):
    """ws without the words at GONE, branch offsets re-aimed; and {old index: new index}."""
    keep = [i for i in range(len(ws)) if i not in gone]
    new = {old: k for k, old in enumerate(keep)}
    out = []
    for old in keep:
        w, o = ws[old], branch_offset(ws[old])
        if o is not None:
            t = bisect.bisect_left(keep, old + 1 + o)
            w = (w & 0xFFFF0000) | ((t - new[old] - 1) & 0xFFFF)
        out.append(w)
    return out, new


def compare(ours, kinds, target, n):
    """[differing indices], ours' length, the target's length. KINDS: {index: relocation type}."""
    ours, target = list(ours), list(target)
    def padded(ws): return len(ws) >= 2 and ws[-1] == 0 and not is_jump(ws[-2])
    while len(ours) > n and padded(ours):
        ours.pop()                                             # alignment past the target's end
    if len(ours) == n - 1 and padded(target):
        n -= 1; target = target[:n]                            # the target's alignment nop after a tail jump
    mask = lambda i: MASK.get(kinds.get(i), 0xFFFFFFFF)
    bad = [i for i in range(max(n, len(ours)))
           if i >= len(ours) or i >= n or (ours[i] & mask(i)) != (target[i] & mask(i))]
    return bad, len(ours), n


# ---- checking addresses

class Addresses:
    def __init__(self, obj, symbols, own, original):
        self.obj, self.symbols, self.own, self.orig = obj, symbols, own, original
        self.wrong, self.checked, self.unchecked = [], 0, []
        self.rodata_refs = {}        # section: sorted offsets the code or tables point at

    def where(self, name):
        if name in self.own:
            return self.own[name]
        return self.symbols.address(name)

    def text_address(self, off, fname, faddr, fstart, remap):
        """The game address of our .text offset OFF."""
        for v, z, n in self.obj.functions:
            if v <= off < v + z:
                if n == fname:
                    i = (off - fstart) // 4
                    return faddr + 4 * remap.get(i, i)
                a = self.symbols.function.get(n)
                return None if a is None else a + off - v
        return None

    def note(self, at, what, ours, theirs):
        if ours == theirs:
            self.checked += 1
        else:
            self.wrong.append(f"+{at:#x} {what}: ours {'?' if ours is None else hex(ours)}, original {theirs:#x}")

    def data(self, section, off, at, what, theirs):
        """A reference to the file's own data at SECTION+OFF; the original's address THEIRS."""
        if section in READ_ONLY:
            self.read_only(section, off, at, what, theirs)
            return
        sym = self.obj.local_at(section, off)
        if not sym and section in self.obj.bytes:
            self.read_only(section, off, at, what + " (the compiler's literal)", theirs)   # e.g. a local array's initialiser
            return
        if not sym or sym[0] not in self.own:
            self.wrong.append(f"+{at:#x} {what}: the file's own {section} data "
                              f"{sym[0] if sym else '+%#x' % off} isn't OWN(address) (include/rlh.h)")
            return
        self.note(at, f"{what} {sym[0]}" + (f"+{off - sym[1]:#x}" if off != sym[1] else ""),
                  self.own[sym[0]] + off - sym[1], theirs)

    def read_only(self, section, off, at, what, theirs, depth=0):
        """Our bytes at SECTION+OFF against the original's at THEIRS: up to the next place anything points at."""
        ours = self.obj.bytes.get(section, b"")
        starts = sorted(self.rodata_refs.get(section, ()))
        k = bisect.bisect_right(starts, off)
        end = starts[k] if k < len(starts) else len(ours)
        chunk = ours[off:end]
        last = max((i for i, b in enumerate(chunk) if b), default=-1)
        chunk = chunk[:min(len(chunk), last + 2)]                # through one NUL: not our alignment padding
        relocated = {o - off: (kind, sym) for o, kind, sym in self.obj.relocs.get(section, ()) if off <= o < off + len(chunk)}
        game = self.orig.read(theirs, len(chunk))
        if game is None:
            self.wrong.append(f"+{at:#x} {what}: {section}+{off:#x} points at {theirs:#x}, outside the executable")
            return
        for i in range(0, len(chunk)):
            if any(i - r in range(4) for r in relocated):
                continue
            if chunk[i] != game[i]:
                self.wrong.append(f"+{at:#x} {what}: {section}+{off:#x} byte {i} differs from the original's at {theirs:#x}")
                return
        self.checked += 1
        for r, (kind, sym) in sorted(relocated.items()):
            if kind != "R_MIPS_32" or r + 4 > len(chunk):
                self.unchecked.append(f"{section}+{off + r:#x} {kind}"); continue
            a = struct.unpack_from("<I", chunk, r)[0]
            g = struct.unpack_from("<I", game, r)[0]
            if sym == ".text":
                exp = self.text_address(a, None, None, None, {})
                self.note(at, f"{what} {section}+{off + r:#x} (code address)", exp, g)
            elif sym in READ_ONLY:
                if depth < 2:
                    self.read_only(sym, a, at, f"{what} -> {section}+{off + r:#x}", g, depth + 1)
            elif sym.startswith("."):
                self.unchecked.append(f"{section}+{off + r:#x} points into {sym}")
            else:
                self.note(at, f"{what} {section}+{off + r:#x} -> {sym}", (self.where(sym) or 0) + a, g)

    def function(self, fname, faddr, fstart, ours, target, remap):
        """Every relocation of the function at our .text FSTART, OURS its words, TARGET the original's."""
        rel = [(o, k, s) for o, k, s in self.obj.relocs.get(".text", ()) if fstart <= o < fstart + 4 * len(ours)]
        hi = {}
        idx = lambda o: (o - fstart) // 4
        for o, kind, sym in rel:
            i = idx(o)
            j = remap.get(i, i) if remap else i
            if j >= len(target):
                continue
            w, t = ours[i], target[j]
            at = 4 * j
            if kind == "R_MIPS_HI16":
                hi[sym] = (i, j)
            elif kind == "R_MIPS_LO16":
                if sym not in hi:
                    self.unchecked.append(f"+{at:#x} %lo({sym}) without %hi"); continue
                hi_i, hi_j = hi[sym]
                ahl = ((ours[hi_i] & 0xFFFF) << 16) + sext16(w)
                theirs = (((target[hi_j] & 0xFFFF) << 16) + sext16(t)) & 0xFFFFFFFF
                if sym == ".text":
                    self.note(at, "a code address", self.text_address(ahl, fname, faddr, fstart, remap), theirs)
                elif sym.startswith("."):
                    self.data(sym, ahl, at, "%hi/%lo", theirs)
                else:
                    a = self.where(sym)
                    self.note(at, f"%hi/%lo {sym}" + (f"+{ahl:#x}" if ahl else ""), None if a is None else (a + ahl) & 0xFFFFFFFF, theirs)
            elif kind == "R_MIPS_26":
                a26 = (w & 0x3FFFFFF) << 2
                theirs = ((t & 0x3FFFFFF) << 2) | ((faddr + at + 4) & 0xF0000000)
                if sym == ".text":
                    self.note(at, "jump", self.text_address(a26, fname, faddr, fstart, remap), theirs)
                else:
                    a = self.where(sym)
                    self.note(at, f"call {sym}", None if a is None else a + a26, theirs)
            elif kind in ("R_MIPS_GPREL16", "R_MIPS_LITERAL"):
                theirs = (sc.GP + sext16(t)) & 0xFFFFFFFF
                if sym.startswith("."):
                    self.data(sym, sext16(w) + self.obj.gp0, at, "gp-relative", theirs)
                else:
                    a = self.where(sym)
                    self.note(at, f"gp-relative {sym}", None if a is None else a + sext16(w), theirs)
            else:
                self.unchecked.append(f"+{at:#x} {kind} {sym}")


def rodata_refs(obj):
    """{section: offsets the code or a table points at} in our read-only sections."""
    out = {}
    text = obj.relocs.get(".text", [])
    words = obj.bytes.get(".text", b"")
    hi = {}
    for o, kind, sym in text:
        w = struct.unpack_from("<I", words, o)[0]
        if kind == "R_MIPS_HI16":
            hi[sym] = w
        elif kind == "R_MIPS_LO16" and sym in CONTENT and sym in hi:
            out.setdefault(sym, set()).add(((hi[sym] & 0xFFFF) << 16) + sext16(w))
        elif kind in ("R_MIPS_GPREL16", "R_MIPS_LITERAL") and sym in CONTENT:
            out.setdefault(sym, set()).add(sext16(w) + obj.gp0)
    for sec in READ_ONLY:
        for o, kind, sym in obj.relocs.get(sec, ()):
            out.setdefault(sec, set()).add(o)                  # a table entry starts here
            if sym in READ_ONLY and kind == "R_MIPS_32":
                out.setdefault(sym, set()).add(struct.unpack_from("<I", obj.bytes[sec], o)[0])
    return out


# ---- one file

SYMBOLS = ORIG = COUNTS = None


def setup():
    global SYMBOLS, ORIG, COUNTS
    SYMBOLS, ORIG, COUNTS = sc.Symbols(), Original(sc.ELF), instruction_counts()


def check(job):
    src, strict, show = job
    if SYMBOLS is None:
        setup()
    lines, ok = [], True
    with tempfile.TemporaryDirectory() as work:
        obj_path = os.path.join(work, "match.o")
        env = dict(os.environ, MATCH_BUILD="1")
        b = subprocess.run([os.path.join(HERE, "build.sh"), src, obj_path], capture_output=True, text=True, env=env)
        if b.returncode:
            return False, [f"{src}: BROKEN (the match build: {(b.stderr.strip().splitlines() or ['?'])[-1][:160]})"]
        try:
            own = sc.own_addresses(src)
        except SystemExit as e:
            return False, [f"{src}: BROKEN ({e})"]
        named = {}
        for n, a in list(SYMBOLS.ours.items()) + list(SYMBOLS.data.items()):
            named.setdefault(a, n)
        for n, a in own.items():
            if named.get(a, n) != n:
                return False, [f"{src}: BROKEN (OWN {n} at {a:#x}, which is already named {named[a]}: use that name)"]
        obj = Obj(obj_path)
        addrs = Addresses(obj, SYMBOLS, own, ORIG)
        addrs.rodata_refs = rodata_refs(obj)
        mine = [(v, z, n) for v, z, n in obj.functions if n in SYMBOLS.function]
        if not mine:
            return False, [f"{src}: BROKEN (defines none of the export's functions)"]
        for v, z, n in mine:
            faddr = SYMBOLS.function[n]
            count = COUNTS.get(faddr) or (SYMBOLS.end(faddr) - faddr) // 4
            target = ORIG.words(faddr, count)
            ours = obj.text_words(v, z)
            kinds = {(o - v) // 4: k for o, k, s in obj.relocs.get(".text", ()) if v <= o < v + z}
            bad, lo, lt = compare(ours, kinds, target, count)
            verdict, remap = None, {}
            if not bad:
                verdict = f"MATCH ({lt} words"
            elif not strict:
                gone = partner_nops(ours)
                if gone:
                    dropped, remap = drop(ours, set(gone))
                    kinds2 = {remap[i]: k for i, k in kinds.items() if i in remap}
                    bad2, _, lt2 = compare(dropped, kinds2, target, count)
                    if not bad2:
                        verdict = (f"MATCH except nops ({lt2} words; {len(gone)} assembler nop(s) after mtc1 dropped "
                                   f"at ours " + ", ".join(f"+{4 * i:#x}" for i in gone))
                    else:
                        remap = {}
            if verdict is None:
                ok = False
                lines.append(f"{src}: {n}: NO MATCH ({len(bad)} word(s) differ, ours {lo} words, original {lt}, "
                             f"first at +{4 * bad[0]:#x})")
                if show:
                    lines.append(subprocess.run([sys.executable, "-I", os.path.join(HERE, "cmp.py"), sc.ELF, obj_path, n,
                                                 hex(faddr), "--show", "--len", str(count)],
                                                capture_output=True, text=True).stdout.rstrip())
                continue
            addrs.wrong, addrs.unchecked, addrs.checked = [], [], 0
            addrs.function(n, faddr, v, ours, target, remap)
            if addrs.wrong:
                ok = False
                lines.append(f"{src}: {n}: WRONG ADDRESS (the words match; {len(addrs.wrong)} of "
                             f"{addrs.checked + len(addrs.wrong)} addresses wrong)")
                lines += ["    " + w for w in addrs.wrong]
            else:
                extra = f"; unchecked: {', '.join(addrs.unchecked)}" if addrs.unchecked else ""
                lines.append(f"{src}: {n}: {verdict}, {addrs.checked} addresses right{extra})")
        # the normal build must still link, as swap_check.py and linkhash.py link it
        try:
            with contextlib.redirect_stderr(io.StringIO()):
                sc.link(src, SYMBOLS, work)
        except SystemExit as e:
            ok = False
            lines.append(f"{src}: BROKEN (the normal build doesn't link: {str(e).splitlines()[0][:160] if str(e) else '?'})")
    return ok, lines


def main(argv):
    os.environ.pop("MATCH_BUILD", None)          # the normal build's link must not see it
    strict, show, jobs, srcs = "--strict" in argv, "--show" in argv, os.cpu_count() or 1, []
    it = iter(argv)
    for a in it:
        if a == "-j":
            jobs = int(next(it))
        elif not a.startswith("--"):
            srcs.append(a)
    if not srcs:
        raise SystemExit(__doc__)
    if len(srcs) == 1 or jobs == 1:
        results = [check((s, strict, show)) for s in srcs]
    else:
        with multiprocessing.Pool(min(jobs, len(srcs))) as pool:
            results = pool.map(check, [(s, strict, show) for s in srcs])
    for _, lines in results:
        print("\n".join(lines))
    good = sum(ok for ok, _ in results)
    if len(srcs) > 1:
        print(f"{good} of {len(srcs)} files match")
    return 0 if good == len(srcs) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
