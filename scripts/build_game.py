"""build_game.py [--ours] [--layout] [--out FILE]: the whole game, SLUS_200.37, built from this repository's C.

Compiles every file in src/ in the match build (scripts/build.sh, the game's own compiler and assembler), puts each
function where the original has it, works out every address in it from the names the C uses (the headers' AT/AT_ABS,
the file's OWN, the export), and writes build/game/SLUS_200.37. Then it compares the file's SHA-1 with the disc's.

What isn't this repository's comes from the disc's own file, cut out as it is: the libraries (Sony's, RenderWare's,
libc ...), the VU microcode, the game's variables and tables (AGENTS.md: "Game code only"), and the functions whose C
doesn't match yet (their first line says UNCHECKED). The game's code region starts out filled with a marker, and only
those named functions, crt0's `entry` and the words between functions are copied into it, each counted in the report. The
words between functions must be ones the game can't run: a jump to one, a pointer to one or code that runs on into one
stops the build, and so does a function of the export that no file has. So nothing of the original's gets in unseen.

    --ours     our own C for the functions that don't match too: all of the game's code from src/. That file differs
               from the disc's (the report says in how many words) and has to be played to be checked
    --layout   find again where each file's own strings, constants and jump tables go, from the original's code, and
               write research/game-layout.tsv; needed when a file's own read-only data changes. The build reads only
               that list: it never takes an address from the original's code
    --out      write the game to FILE

A file is compiled again only when it, a header it includes or the build scripts changed (build/game/obj).

Exit 0 when the file is the disc's, byte for byte (with --ours: when only the unmatched functions differ).
"""
import argparse
import collections
import glob
import hashlib
import multiprocessing
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import match_check as mc  # noqa: E402
import swap_check as sc  # noqa: E402

OUT = os.path.join(ROOT, "build", "game")
LAYOUT = os.path.join(ROOT, "research", "game-layout.tsv")
MARKER = 0xDEADC0DE                      # an instruction no game function has: a word nothing wrote
LITERAL = {".lit4": 4, ".lit8": 8}
UNCHECKED = re.compile(r"\A(?:\s*#define[^\n]*\n)*\s*/\*[^\n]*(?:\n[^\n]*)?\bUNCHECKED\b")


class LinkError(Exception):
    pass


# ---- one file

INCLUDES = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)


def parts(src):
    """SRC and every header it includes, directly or not (include/ holds them all)."""
    todo, seen = [src], []
    while todo:
        p = todo.pop()
        if p in seen or not os.path.exists(p):
            continue
        seen.append(p)
        with open(p) as f:
            todo += [os.path.join("include", n) for n in INCLUDES.findall(f.read())]
    return sorted(seen)


def key(src):
    """What SRC's object depends on, as one hash."""
    h = hashlib.sha1("|".join(os.environ.get(v, "") for v in ("RLH_CC", "CFLAGS_EXTRA", "RLH_INCLUDE")).encode())
    for p in parts(src) + [os.path.join(HERE, n) for n in ("build.sh", "cc.sh")]:
        with open(p, "rb") as f:
            h.update(p.encode() + b"\0" + f.read())
    return h.hexdigest()


def compile_one(src):
    """Builds SRC's match-build object unless the one there is still right; returns (an error or None, compiled)."""
    obj = os.path.join(OUT, "obj", os.path.basename(src)[:-2] + ".o")
    k, note = key(src), obj + ".key"
    if os.path.exists(obj) and os.path.exists(note):
        with open(note) as f:
            if f.read() == k:
                return None, False
    if os.path.exists(note):
        os.remove(note)
    r = subprocess.run([os.path.join(HERE, "build.sh"), src, obj], capture_output=True, text=True,
                       env=dict(os.environ, MATCH_BUILD="1"))
    if r.returncode:
        return f"{src}: {(r.stderr.strip().splitlines() or ['?'])[-1][:200]}", True
    with open(note, "w") as f:
        f.write(k)
    return None, True


class File:
    """One object, its functions' places and its own data, ready to be put into the game."""

    def __init__(self, src, layout):
        self.src, self.name = src, os.path.basename(src)[:-2]
        self.obj = mc.Obj(os.path.join(OUT, "obj", self.name + ".o"))
        self.own = sc.own_addresses(src)
        self.addresses = mc.Addresses(self.obj, mc.SYMBOLS, self.own, mc.ORIG)
        self.blocks, self.addresses.blocks, placed = mc.function_blocks(self.obj)
        left = [n for _, _, n in self.obj.functions if n not in placed]
        if left:
            raise LinkError(f"{src}: no place for {', '.join(left)}")
        self.layout = layout                 # {(section, start): address} of the file's own read-only data
        self.used = set()                    # the ones a relocation reaches
        self.finding = None                  # --layout: {(section, start): address}, as the original's code has them

    def item(self, section, off):
        """(start, end) of the string, table or constant of the file's own that holds SECTION+OFF."""
        if section in LITERAL:
            n = LITERAL[section]
            return off // n * n, off // n * n + n
        for s, e in (self.obj.items or {}).get(section, ()):
            if s <= off < e or off == e == s:
                return s, e
        raise LinkError(f"{self.src}: nothing at {section}+{off:#x}")

    def own_data(self, section, off, theirs):
        """The game address of the file's own data at SECTION+OFF (THEIRS: where the original's code points, used
        only with --layout)."""
        if section not in mc.READ_ONLY:
            sym = self.obj.local_at(section, off)
            if sym:
                a = self.own.get(sym[0], mc.SYMBOLS.address(sym[0]))
                if a is None:
                    raise LinkError(f"{self.src}: no address for {sym[0]}")
                return a + off - sym[1]
        start, end = self.item(section, off)
        key = (section, start)
        self.used.add(key)
        if self.finding is not None:
            at = theirs - (off - start)
            if self.finding.setdefault(key, at) != at:
                raise LinkError(f"{self.src}: {section}+{start:#x} at {at:#x} and {self.finding[key]:#x}")
            return theirs
        if key not in self.layout:
            raise LinkError(f"{self.src}: {section}+{start:#x} isn't in research/game-layout.tsv (build_game.py --layout)")
        return self.layout[key] + off - start

    def value(self, sym, addend, theirs):
        """S + A: the game address a relocation against SYM with ADDEND means."""
        if sym == ".text":
            a = self.addresses.text_address(addend, None, None, None, {})
        elif sym.startswith("."):
            return self.own_data(sym, addend, theirs)
        else:
            local = [v for v, z, n in self.obj.functions if n == sym and n not in mc.SYMBOLS.function]
            if local:
                a = self.addresses.text_address(local[0] + addend, None, None, None, {})
            else:
                a = self.addresses.where(sym)
                a = None if a is None else a + addend
        if a is None:
            raise LinkError(f"{self.src}: no address for {sym}{addend:+#x}")
        return a & 0xFFFFFFFF

    def text(self, start, size, addr, original):
        """The words of our .text [START, START+SIZE) as they are at ADDR. ORIGINAL: the game's words there, read only
        with --layout."""
        words = self.obj.text_words(start, size)
        out, waiting, last = list(words), {}, {}
        theirs = (lambda i: original[i]) if original else (lambda i: 0)
        for off, kind, sym in self.obj.relocs.get(".text", ()):
            if not start <= off < start + size:
                continue
            i = (off - start) // 4
            w = words[i]
            if kind == "R_MIPS_26":
                pc = addr + 4 * i + 4
                a = self.value(sym, (w & 0x3FFFFFF) << 2, None)
                if a & 3 or (a ^ pc) & 0xF0000000:
                    raise LinkError(f"{self.src}: jump to {a:#x}")
                out[i] = w & 0xFC000000 | a >> 2 & 0x3FFFFFF
            elif kind == "R_MIPS_HI16":
                waiting.setdefault(sym, []).append(i)
                last[sym] = last[(sym, w >> 16 & 31)] = i
            elif kind == "R_MIPS_LO16":
                # every %hi still waiting pairs with its symbol's next %lo; a later %lo uses the %hi of its own base
                # register (match_check.Addresses.function)
                for h in waiting.pop(sym, None) or [last.get((sym, w >> 21 & 31), last.get(sym))]:
                    if h is None:
                        raise LinkError(f"{self.src}: %lo({sym}) without %hi")
                    addend = ((words[h] & 0xFFFF) << 16) + mc.sext16(w)
                    a = self.value(sym, addend, ((theirs(h) & 0xFFFF) << 16) + mc.sext16(theirs(i)) & 0xFFFFFFFF)
                    high = words[h] & 0xFFFF0000 | (a + 0x8000) >> 16 & 0xFFFF
                    if out[h] not in (words[h], high):
                        raise LinkError(f"{self.src}: one %hi({sym}) for two addresses")
                    out[h] = high
                    out[i] = w & 0xFFFF0000 | a & 0xFFFF
            elif kind in ("R_MIPS_GPREL16", "R_MIPS_LITERAL"):
                bias = self.obj.gp0 if sym.startswith(".") or sym in self.obj.defined else 0
                a = self.value(sym, mc.sext16(w) + bias, (sc.GP + mc.sext16(theirs(i))) & 0xFFFFFFFF)
                d = a - sc.GP
                if not -0x8000 <= d < 0x8000:
                    raise LinkError(f"{self.src}: {sym} at {a:#x} is out of gp's reach")
                out[i] = w & 0xFFFF0000 | d & 0xFFFF
            else:
                raise LinkError(f"{self.src}: a {kind} relocation")
        if waiting:
            raise LinkError(f"{self.src}: a %hi no %lo uses: {', '.join(waiting)}")
        return out

    def data(self):
        """[(address, bytes)] of the file's own strings, constants and tables that something points at. A table may
        point at more of them, so this goes on until there are no new ones."""
        done, out = set(), []
        while self.used - done:
            key = sorted(self.used - done)[0]
            done.add(key)
            section, start = key
            start, end = self.item(section, start)
            at = (self.finding if self.finding is not None else self.layout)[key]
            chunk = bytearray(self.obj.bytes[section][start:end])
            for off, kind, sym in self.obj.relocs.get(section, ()):
                if start <= off < end:
                    if kind != "R_MIPS_32":
                        raise LinkError(f"{self.src}: a {kind} relocation in {section}")
                    game = mc.ORIG.words(at + off - start, 1)[0] if self.finding is not None else None
                    a = self.value(sym, struct.unpack_from("<I", chunk, off - start)[0], game)
                    struct.pack_into("<I", chunk, off - start, a)
            out.append((at, bytes(chunk)))
        return out


def link_one(job):
    """(src, [(address, words' bytes, function)], [(address, bytes)], layout found or None, unchecked, error)."""
    src, layout, find = job
    try:
        f = File(src, layout)
        if find:
            f.finding = {}
        code = []
        for start, size, name, addr, stop in f.blocks:
            original = mc.ORIG.words(addr, size // 4) if find else None
            words = f.text(start, size, addr, original)
            # the assembler's alignment past the end of the function's place in the game
            limit = stop if stop is not None else mc.range_end(addr, name) if name in mc.SYMBOLS.function else None
            while limit is not None and addr + 4 * len(words) > limit and words[-1] == 0 and not mc.is_jump(words[-2]):
                words.pop()
            if limit is not None and addr + 4 * len(words) > limit:
                raise LinkError(f"{src}: {name} is {addr + 4 * len(words) - limit:#x} bytes too long for its place")
            code.append((addr, struct.pack(f"<{len(words)}I", *words), name))
        unchecked = bool(UNCHECKED.match(open(src).read()))
        return src, code, f.data(), f.finding, unchecked, None
    except LinkError as e:
        return src, [], [], None, False, str(e)
    except SystemExit as e:                  # swap_check's own complaints: they must not end a pool's worker
        return src, [], [], None, False, f"{src}: {e}"


# ---- the whole game

def read_layout():
    """{src: {(section, start): address}} of research/game-layout.tsv."""
    out = collections.defaultdict(dict)
    if os.path.exists(LAYOUT):
        for line in open(LAYOUT):
            p = line.rstrip("\n").split("\t")
            if len(p) == 4 and p[0] != "file":
                out[p[0]][(p[1], int(p[2], 16))] = int(p[3], 16)
    return out


def write_layout(found):
    with open(LAYOUT, "w") as f:
        f.write("# Where each file's own read-only data goes in the game (scripts/build_game.py --layout writes this):\n"
                "# the string, constant or jump table at this offset of the object's section, and its address.\n"
                "file\tsection\toffset\taddress\n")
        for src in sorted(found):
            for (section, start), at in sorted(found[src].items()):
                f.write(f"{src}\t{section}\t{start:#x}\t{at:#x}\n")


class Image:
    """The game's one loaded segment, with who wrote each byte."""

    def __init__(self, elf):
        self.elf = bytearray(elf)
        off, = struct.unpack_from("<I", elf, 0x1C)
        _, self.off, self.base, _, self.size, _, _, _ = struct.unpack_from("<8I", elf, off)
        self.owner = {}                      # address of a written word or byte: what wrote it

    def at(self, addr, n):
        if not self.base <= addr <= addr + n <= self.base + self.size:
            raise LinkError(f"{addr:#x}+{n:#x} is outside the game's file")
        return self.off + addr - self.base

    def get(self, addr, n):
        i = self.at(addr, n)
        return bytes(self.elf[i:i + n])

    def put(self, addr, data, who):
        """Writes DATA; the same bytes may come from several files (one string of an original file that is several of
        ours), different ones may not."""
        i = self.at(addr, len(data))
        for k, b in enumerate(data):
            if addr + k in self.owner and self.elf[i + k] != b:
                raise LinkError(f"{who} and {self.owner[addr + k]} both write {addr + k:#x}")
            self.owner[addr + k] = who
        self.elf[i:i + len(data)] = data


def ends_flow(w):
    """Whether nothing runs on past this jump and its delay slot: j, jr, or b."""
    return w >> 26 == 2 or (w >> 26 == 0 and w & 63 == 8) or w >> 16 == 0x1000


def reached(img, dead):
    """[what reaches it] for the DEAD words the game could run: a jump or branch to one, a pointer to one, or code
    before one that doesn't end in a jump. They come from the disc, so there must be none."""
    dead, out, read = set(dead), [], lambda a: struct.unpack("<I", img.get(a, 4))[0]
    for a in range(*sc.CODE, 4):
        w, to = read(a), None
        op = w >> 26
        if op in (2, 3):
            to = (w & 0x3FFFFFF) << 2
        elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op in (16, 17, 18) and w >> 21 & 31 == 8):
            to = a + 4 + 4 * mc.sext16(w)
        if to in dead and a not in dead:
            out.append(f"{a:#x} ({mc.SYMBOLS.code_name(a)}) jumps to {to:#x}")
    for a in range(sc.CODE[1] + 3 & ~3, img.base + img.size - 3, 4):
        if read(a) in dead:
            out.append(f"the word at {a:#x} points at {read(a):#x}")
    for a in sorted(dead):
        p = a - 4
        while p not in dead and read(p) == 0 and not ends_flow(read(p - 4)):
            p -= 4                           # back over alignment
        if p not in dead and not ends_flow(read(p - 4)):
            out.append(f"{mc.SYMBOLS.code_name(p)} runs on into {a:#x}")
    return out


def build(ours, results, original):
    """The image and its report's numbers."""
    img = Image(original)
    lo, hi = sc.CODE[0], game_end()
    img.elf[img.at(lo, 0):img.at(hi, 0)] = struct.pack("<I", MARKER) * ((hi - lo) // 4)
    disc = Image(original)
    borrowed, functions = [], []
    for src, code, data, _, unchecked, _ in results:
        for addr, words, name in code:
            if unchecked and not ours:
                borrowed.append(name)
                img.put(addr, disc.get(addr, len(words)), f"the disc ({name})")
            else:
                functions.append((addr, len(words), name, src))
                img.put(addr, words, src)
        for addr, chunk in data:
            img.put(addr, chunk, src)
    entry = mc.SYMBOLS.function["entry"]
    if entry not in img.owner:
        img.put(entry, disc.get(entry, mc.SYMBOLS.end(entry) - entry), "the disc (entry)")
        borrowed.append("entry")
    inside = mc.INSIDE                       # the export's names for a jump table's cases, in their owner's file
    missing = [n for a, n in mc.SYMBOLS.functions if lo <= a < hi and a not in img.owner and n not in inside]
    if missing:
        raise LinkError("in no file of src/: " + ", ".join(missing[:20]))
    zeros, dead = 0, []
    for a in range(lo, hi, 4):               # what no function of ours has: alignment, and words nothing reaches
        if a not in img.owner:
            w = disc.get(a, 4)
            if w == bytes(4):
                zeros += 1
            else:
                dead.append(a)
            img.put(a, w, "the disc (no function)")
    live = reached(img, dead)
    if live:
        raise LinkError("the game reaches words no file of src/ has:\n" + "\n".join(live[:20]))
    return img, borrowed, functions, zeros, dead


def game_end():
    """Where the game's own code ends: past its last function in src/."""
    names = {os.path.basename(p)[:-2] for p in glob.glob(os.path.join(ROOT, "src", "*.c"))}
    return max(mc.SYMBOLS.end(a) for a, n in mc.SYMBOLS.functions if n in names)


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    p.add_argument("--ours", action="store_true")
    p.add_argument("--layout", action="store_true")
    p.add_argument("--out")
    args = p.parse_args()
    os.chdir(ROOT)
    os.environ.pop("MATCH_BUILD", None)
    os.makedirs(os.path.join(OUT, "obj"), exist_ok=True)
    srcs = sorted(glob.glob("src/*.c"))
    mc.setup()                               # before the pool: its workers share it
    jobs = os.cpu_count() or 1
    with multiprocessing.Pool(jobs) as pool:
        built = pool.map(compile_one, srcs, chunksize=8)
        errors = [e for e, _ in built if e]
        if errors:
            sys.exit("doesn't build:\n" + "\n".join(errors))
        layout = read_layout()
        results = pool.map(link_one, [(s, layout.get(s, {}), args.layout) for s in srcs], chunksize=8)
    errors = [r[5] for r in results if r[5]]
    if errors:
        sys.exit(f"{len(errors)} file(s) don't link:\n" + "\n".join(errors[:40]))
    if args.layout:
        write_layout({r[0]: r[3] for r in results})
        print(f"{os.path.relpath(LAYOUT)}: {sum(len(r[3]) for r in results)} strings, constants and tables")
    original = sc.slurp(sc.ELF, True)
    try:
        img, borrowed, functions, zeros, dead = build(args.ours, results, original)
    except LinkError as e:
        sys.exit(str(e))
    out = args.out or os.path.join(OUT, "SLUS_200.37" if not args.ours else "SLUS_200.37.ours")
    with open(out, "wb") as f:
        f.write(img.elf)
    with open(os.path.join(OUT, "map.tsv"), "w") as f:
        f.write("address\tbytes\tfunction\tfile\n")
        for a, n, name, src in sorted(functions):
            f.write(f"{a:#x}\t{n}\t{name}\t{src}\n")

    lo, hi = sc.CODE[0], game_end()
    code = sum(n for _, n, _, _ in functions)
    data = len({a for a, who in img.owner.items() if a >= hi})
    print(f"compiled {sum(c for _, c in built)} of {len(srcs)} files, the others are as they were")
    print(f"{len(functions)} blocks of functions from src/: {code} of the game's {hi - lo} bytes of code "
          f"({100 * code / (hi - lo):.2f}%), and {data} bytes of strings, constants and jump tables")
    print(f"from the disc inside the game's code: {', '.join(borrowed) or 'no function'}; {zeros} alignment words; "
          f"{len(dead)} dead words between functions, which nothing reaches (checked)")
    print("from the disc outside it: the libraries, the VU microcode, the game's variables and tables")
    differ = [img.base + i - img.off for i in range(img.off, img.off + img.size, 4) if img.elf[i:i + 4] != original[i:i + 4]]
    same = bytes(img.elf) == original
    print(f"{os.path.relpath(out)}: SHA-1 {hashlib.sha1(img.elf).hexdigest()}, the disc's {hashlib.sha1(original).hexdigest()}: "
          + ("the same file" if same else f"DIFFERENT in {len(differ)} words"))
    if same:
        return 0
    where = collections.Counter(img.owner.get(a, "?") for a in differ)
    for who, n in where.most_common(20):
        print(f"    {who}: {n} word(s), first at {min(a for a in differ if img.owner.get(a, '?') == who):#x}")
    allowed = {r[0] for r in results if r[4]}
    return 0 if args.ours and set(where) <= allowed else 1


if __name__ == "__main__":
    sys.exit(main())
