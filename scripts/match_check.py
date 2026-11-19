"""match_check.py [--show] [-j N] SRC [SRC ...]: does each file's C compile to the original's code?

Builds each file in the match build (MATCH_BUILD=1: include/rlh.h's game form of globals, and the game's own
assembler, SN Systems' ps2eeas: scripts/build.sh) and compares every function it defines that the Ghidra export
names with the original's instructions, word for word. Then it checks every address the code uses, which the word
compare masks: calls and other files' globals against the names' addresses (the export, the headers' AT/AT_ABS,
the file's OWN), the file's own globals against its OWN(...) addresses, and the read-only data the code points at
(strings, constants, jump tables) against the original's bytes. Last, it links the normal build as swap_check.py
does, so the file stays usable there.

A verdict line per function:
  MATCH                 every word equal and every address right (when the export's range runs past the function's
                        end, a jump and its delay slot, the rest is said and not compared: a merged routine or dead
                        words)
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


def section_bytes(obj, section):
    """One section's bytes, through a file of its own: objcopy can replace an output path with a regular file, and
    "/dev/stdout" here once became one while several checks ran at once (2026-11-09), breaking every later check."""
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, "section.bin")
        subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", section, obj, out], check=True,
                       capture_output=True)
        return open(out, "rb").read() if os.path.exists(out) else b""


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
                self.bytes[s] = section_bytes(path, s)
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
        self.defined = {n for s, v, z, n, _ in self.symbols if s not in ("*UND*", "*ABS*")}

    def text_words(self, start, size):
        return list(struct.unpack("<%dI" % (size // 4), self.bytes[".text"][start:start + size]))

    def local_at(self, section, off):
        """(name, value) of the file's own data symbol in SECTION that holds offset OFF."""
        best = None
        for s, v, z, n, _ in self.symbols:
            if s == section and v <= off < v + max(z, 1) and not n.startswith("$"):
                best = (n, v)
        return best


# ---- comparing words

def is_jump(w):
    return (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 0x3F) in (8, 9))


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
        self.blocks = {}             # function: (our .text start, end, its game address), with the file-local ones after it

    def where(self, name):
        if name in self.own:
            return self.own[name]
        return self.symbols.address(name)

    def text_address(self, off, fname, faddr, fstart, remap):
        """The game address of our .text offset OFF."""
        block = self.blocks.get(fname)
        if block and block[0] <= off < block[1]:
            i = (off - fstart) // 4
            return faddr + 4 * remap.get(i, i)
        for start, end, at in self.blocks.values():
            if start <= off < end:
                return at + off - start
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
        relocated = {o - off: (kind, sym) for o, kind, sym in self.obj.relocs.get(section, ()) if off <= o < end}
        last = max([i for i, b in enumerate(chunk) if b] + [r + 2 for r in relocated], default=-1)
        chunk = chunk[:min(len(chunk), last + 2)]                # through one NUL or the last relocated word, not padding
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
                local = [v for v, z, n in self.obj.functions if n == sym and n not in self.symbols.function]
                if sym == ".text":
                    self.note(at, "jump", self.text_address(a26, fname, faddr, fstart, remap), theirs)
                elif local:
                    self.note(at, f"call {sym}", self.text_address(local[0] + a26, fname, faddr, fstart, remap), theirs)
                else:
                    a = self.where(sym)
                    self.note(at, f"call {sym}", None if a is None else a + a26, theirs)
            elif kind in ("R_MIPS_GPREL16", "R_MIPS_LITERAL"):
                theirs = (sc.GP + sext16(t)) & 0xFFFFFFFF
                if sym.startswith("."):
                    self.data(sym, sext16(w) + self.obj.gp0, at, "gp-relative", theirs)
                else:
                    # the MIPS ABI: A + S + GP0 - GP for a symbol this object defines, A + S - GP for another's
                    a = self.where(sym)
                    bias = self.obj.gp0 if sym in self.obj.defined else 0
                    self.note(at, f"gp-relative {sym}", None if a is None else a + sext16(w) + bias, theirs)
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

SYMBOLS = ORIG = COUNTS = INSIDE = None


def jump_table_cases():
    """{case: owner} for the export's "functions" that are case bodies of another function's jump table
    (research/status-notes.tsv: "a case of OWNER's jump table"). The export starts a new function at each, so
    its owner's range would end at the first; they are compared as part of the owner (2026-11-15: npc_update,
    whose range stopped at npc_state_idle after 91 of its 874 words, found by batch r861)."""
    cases = {}
    path = os.path.join(os.path.dirname(HERE), "research", "status-notes.tsv")
    if os.path.exists(path):
        for line in open(path):
            cols = line.rstrip("\n").split("\t")
            m = re.match(r"a case of (\w+)'s jump table", cols[2]) if len(cols) > 2 else None
            if m:
                cases[cols[0]] = m.group(1)
    return cases


def range_end(faddr, name):
    """Where NAME's range (it starts at FADDR) ends: the next function's start, past any of NAME's own
    jump-table cases (jump_table_cases)."""
    end = SYMBOLS.end(faddr)
    while any(a == end and INSIDE.get(n) == name for a, n in SYMBOLS.functions):
        end = SYMBOLS.end(end)
    return end


def setup():
    global SYMBOLS, ORIG, COUNTS, INSIDE
    SYMBOLS, ORIG, COUNTS = sc.Symbols(), Original(sc.ELF), instruction_counts()
    INSIDE = jump_table_cases()


def check(job):
    # A SystemExit raised in a pool worker (swap_check's "has AT twice", say) ends the worker without a result, and
    # pool.map then waits forever (2026-11-12: two merged headers declared one global twice, and the gate hung).
    try:
        return check_one(job)
    except SystemExit as e:
        return False, [f"{job[0]}: BROKEN ({str(e)[:200]})"]


def check_one(job):
    src, show = job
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
        mine, fns = [], obj.functions
        for k, (v, z, n) in enumerate(fns):
            if n not in SYMBOLS.function:
                continue
            # a file-local (static) function right after this one, inside its export range: the original's own
            # routine there (one the export folds into this function's range, reached by a jump from it), so it is
            # compared word for word as part of this function, and a jump into it resolves to that address
            # (2026-11-13: screen_sprite_draw's sibling at 0x1d1160). Outside the range it stays unchecked, as before.
            holder = SYMBOLS.function[n]
            last = range_end(holder, n)
            cur = [v, v + z, n, holder]          # the block being built: our start, end, its first function, its address

            def close(stop=None):        # STOP: the game address where the next block starts
                addrs.blocks[cur[2]] = (cur[0], cur[1], cur[3])
                mine.append((cur[0], cur[1] - cur[0], cur[2], cur[3], stop))

            for lv, lz, ln in fns[k + 1:]:
                # the assembler aligns each function to 8 bytes, as the game's did: one nop word of padding
                # may sit between them (2026-11-18: the AT_FN callbacks)
                pad = lv - cur[1]
                if ln in SYMBOLS.function or pad not in (0, 4):
                    break
                if pad and any(obj.text_words(cur[1], pad)):
                    break
                at = SYMBOLS.ours.get(ln)
                if at is not None and at != cur[3] + lv - cur[0]:
                    # its header puts it further on: the original has dead words before it that ours lacks
                    # (2026-11-18: an unreachable lwc1 after model_group_measure, before model_scale_atomic_cb).
                    # The block so far ends here; this function starts the next, compared at its own address
                    if at < cur[3] + lv - cur[0] or at + lz > last:
                        break
                    close(at)
                    cur = [lv, lv + lz, ln, at]
                    continue
                if cur[3] + lv + lz - cur[0] > last:
                    break
                cur[1] = lv + lz
            close()
        if not mine:
            return False, [f"{src}: BROKEN (defines none of the export's functions)"]
        for v, z, n, faddr, stop in mine:
            if n not in SYMBOLS.function:      # one compared at its header's address (above): just its own words
                count = z // 4
            else:
                count = COUNTS.get(faddr) or (range_end(faddr, n) - faddr) // 4
            if n in SYMBOLS.function and range_end(faddr, n) != SYMBOLS.end(faddr):    # its jump-table cases follow
                count = (range_end(faddr, n) - faddr) // 4
            if stop is not None:               # the next block, compared on its own, starts there
                count = min(count, (stop - faddr) // 4)
            target = ORIG.words(faddr, count)
            ours = obj.text_words(v, z)
            kinds = {(o - v) // 4: k for o, k, s in obj.relocs.get(".text", ()) if v <= o < v + z}
            bad, lo, lt = compare(ours, kinds, target, count)
            span = (range_end(faddr, n) - faddr) // 4 if n in SYMBOLS.function and stop is None else count
            if bad and count < lo <= span:
                # the coverage map's count stops at the last `jr ra`; a function whose code goes on past it (a
                # switch's case bodies placed after its return, each ending in a jump) is longer: ours is compared
                # with the export's range as far as ours goes (2026-11-12: journal_page_draw, journal_page_input)
                longer = compare(ours, kinds, ORIG.words(faddr, lo), lo)
                if not longer[0]:
                    count, target = lo, ORIG.words(faddr, lo)
                    bad, lo, lt = longer
            verdict, remap = (f"MATCH ({lt} words" if not bad else None), {}
            if bad:
                # the export's range may hold more than this function: a routine merged after it, or dead words
                # after its return. Ours ends in an unconditional jump and its delay slot and every one of its
                # words is the range's start: nothing of ours can reach past its end (a matching branch offset
                # stays inside it; a jump table's entries are checked as addresses below)
                own = list(ours)
                while len(own) > 2 and own[-1] == 0 and not is_jump(own[-2]):
                    own.pop()
                k = len(own)
                ends = k >= 2 and (is_jump(own[-2]) or (own[-2] >> 16) == 0x1000)      # j/jr, or b (beq zero,zero)
                if k < count and ends and not compare(own, kinds, target[:k], k)[0]:
                    verdict = (f"MATCH ({k} words; the export's range runs {count - k} words further, from "
                               f"+{4 * k:#x}: another routine or dead words, not compared")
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
    show, jobs, srcs = "--show" in argv, os.cpu_count() or 1, []
    it = iter(argv)
    for a in it:
        if a == "-j":
            jobs = int(next(it))
        elif not a.startswith("--"):
            srcs.append(a)
    if not srcs:
        raise SystemExit(__doc__)
    if len(srcs) == 1 or jobs == 1:
        results = [check((s, show)) for s in srcs]
    else:
        with multiprocessing.Pool(min(jobs, len(srcs))) as pool:
            results = pool.map(check, [(s, show) for s in srcs])
    for _, lines in results:
        print("\n".join(lines))
    good = sum(ok for ok, _ in results)
    if len(srcs) > 1:
        print(f"{good} of {len(srcs)} files match")
    return 0 if good == len(srcs) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
