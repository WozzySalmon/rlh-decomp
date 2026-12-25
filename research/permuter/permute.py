"""permute.py: decomp-permuter on the functions that don't match yet (research/permuter/README.md).

    permute.py list [--within W] [--all]    the UNCHECKED functions, fewest differing words first (--within: only
                                            those at most W words off; --all: every function that doesn't match,
                                            the replay-checked ones too)
    permute.py setup NAME [NAME ...]        build/permuter/NAME/: base.c, target.o, compile.sh, settings.toml
    permute.py run NAME [NAME ...] [--seconds S] [-j N] [--from FILE]
                                            setup, the permuter for S seconds (default 300) on N threads (default
                                            20), then judge; a row per function in build/permuter/results.tsv
                                            (--from, one NAME: start from FILE, a helper's closest attempt, in
                                            place of the src file; 2026-11-14)
    permute.py judge NAME [NAME ...]        the permuter's best candidates through the match build again: the
                                            words that differ from the original's, as match_check.py counts them
    permute.py batch [--seconds S] [-j N] [--within W] [--again] [--all] [--continue]
                                            `run` over every UNCHECKED function with no row yet (--again: all;
                                            --within: only those at most W words off, the permuter's kind;
                                            --continue: the rows that came closer and didn't match, each going on
                                            from its best try, not the src file)
    permute.py report                       the rows so far: what matched, what came closer, what is left
    permute.py keep                         every try that came closer, its function alone, to
                                            research/permuter/tries/NAME.c, and the rows to
                                            research/permuter/results.tsv: build/ is not committed, and `setup`
                                            clears a function's tries when it is run again

Rows are kept in build/permuter/results.tsv (not committed: a batch runs for hours, and the gate wants a clean tree).

The permuter (github.com/simonlindholm/decomp-permuter; PERMUTER, default /root/tools/decomp-permuter, with its
Python in .venv/) changes the C at random (a temporary for an expression, statements swapped, a type changed ...),
compiles each try and keeps the ones whose instructions come closer to the target's. It is for what the helpers'
runs ended on: register choice and the order of instructions.

Its own score can't be the verdict here: it compares objdump's text. The target (the original's words) has no
relocations of its own; target.o is given base.c's where its instructions line up with ours (target_relocations,
2026-11-21), so a try that gives the original's words scores 0 and the run stops there (--stop-on-zero; before,
every call and global cost a few points in every try and 0 was never reached). `judge` is the verdict: it builds the best-scoring tries as the
match build does and counts the differing words with match_check.py's own compare. A try is the preprocessed file
with one function, in the permuter's formatting, comments gone: it shows what change makes the code match; the
change is then made in src/NAME.c by hand (or by a helper), and match_check.py judges that.
"""
import glob
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(REPO, "scripts"))
os.chdir(REPO)
import match_check as mc   # noqa: E402
import port                # noqa: E402

PERMUTER = os.environ.get("PERMUTER") or "/root/tools/decomp-permuter"
PYTHON = os.path.join(PERMUTER, ".venv", "bin", "python")
TOOLS = os.path.join(port.MAIN, "compilers")          # a helper's tree links compilers/ in; the main checkout's serves
WINE = dict(WINEPREFIX=os.path.join(port.MAIN, "wineprefix32"), WINEDEBUG="-all", WINEARCH="win32")
WORK = os.path.join(REPO, "build", "permuter")
RESULTS = os.path.join(WORK, "results.tsv")
COLUMNS = ["name", "file", "words_before", "words_best", "score_base", "score_best", "seconds", "tries", "best",
           "assembler", "start"]
TOP = 8          # how many of the permuter's best-scoring tries `judge` builds
RUNNING = None   # the permuter's process while `run` waits for it
TRIES = os.path.join(HERE, "tries")
KEPT = os.path.join(HERE, "results.tsv")


def stop(signum, frame):
    """A kill of this script takes the permuter with it: it runs in a session of its own and would go on alone."""
    if RUNNING is not None and RUNNING.poll() is None:
        os.killpg(RUNNING.pid, signal.SIGKILL)
    sys.exit(128 + signum)

COMPILE = """#!/bin/bash
# compile.sh INPUT.c -o OUTPUT.o (decomp-permuter's call): the match build of a file that is already preprocessed.
# SN Systems' build of EE GCC 2.9-991111 at -O2 -G8, then the game's assembler, SN's ps2eeas, both under wibo when
# compilers/wibo is there, else Wine (scripts/build.sh).
mkdir -p {scratch} && tmp=$(mktemp -d -p {scratch})
trap 'rm -rf "$tmp"' EXIT
{front}
(cd "$tmp" && {cc1} -quiet -O2 -G8 {flags} {unit} -o out.s) </dev/null || exit 1
WINEPREFIX={prefix} WINEDEBUG=-all WINEARCH=win32 {run} {sn} -G8 -o "$tmp/out.o" "$tmp/out.s" >"$tmp/as.err" 2>&1
if [ ! -s "$tmp/out.o" ] || grep -q 'Error' "$tmp/as.err"; then cat "$tmp/as.err" >&2; exit 1; fi
cp "$tmp/out.o" "$3"
"""

# The permuter's search with a native GNU assembler (2026-11-13): ps2eeas under Wine was 85 of a try's 90 ms, and
# the permuter made about 105 tries a second on 20 threads; this makes about 500. sn_like.pl rewrites the
# compiler's output so that GNU `as` gives ps2eeas's words; it agreed on 66 of the 84 functions of the first runs
# (the rest: a nop ps2eeas leaves out after an mtc1 to a partner register, the order of the file's own small
# data). `setup` uses it for a function only when both give the same words for base.c, and the verdict is never
# its: `judge` builds with compile-sn.sh.
COMPILE_FAST = """#!/bin/bash
# compile.sh INPUT.c -o OUTPUT.o (decomp-permuter's call), the fast search build: cc1 as in compile-sn.sh, then
# research/permuter/sn_like.pl and the native GNU assembler of ee-gcc2.9-991111. Only where setup found that it
# gives compile-sn.sh's words for base.c; every verdict is compile-sn.sh's.
mkdir -p {scratch} && tmp=$(mktemp -d -p {scratch})
trap 'rm -rf "$tmp"' EXIT
{front}
(cd "$tmp" && {cc1} -quiet -O2 -G8 {flags} {unit} -o out.s) </dev/null || exit 1
perl {sn_like} "$tmp/out.s" > "$tmp/g.s" || exit 1
{gas} -G8 -o "$3" "$tmp/g.s" 2>"$tmp/as.err" || {{ cat "$tmp/as.err" >&2; exit 1; }}
"""


def one(pattern):
    hits = glob.glob(pattern)
    if len(hits) != 1:
        sys.exit(f"permute.py: {pattern}: {len(hits)} files (README.md, \"Setup\": the compilers)")
    return hits[0]


def unchecked(every=False):
    """[(file, function, words differing)] of the files whose first line says UNCHECKED (EVERY: of every file,
    the replay-checked ones too; 2026-11-13), the functions that don't match, fewest words first."""
    files = sorted(f for f in glob.glob("src/*.c")
                   if every or "UNCHECKED (match_check.py" in open(f, errors="replace").readline())
    r = subprocess.run([sys.executable, "scripts/match_check.py", "-j", "20"] + files, capture_output=True, text=True)
    rows = []
    for line in r.stdout.splitlines():
        m = re.match(r"^(src/\S+\.c): (\w+): NO MATCH \((\d+) word", line)
        if m:
            rows += by_function(m.group(1), m.group(2), int(m.group(3)))
    return sorted(rows, key=lambda row: (row[2], row[1]))


def by_function(path, name, words):
    """[(file, function, words differing)] for match_check.py's row of NAME: a file whose AT_FN functions sit in
    NAME's range gets a row per function that differs, so the permuter is pointed at the one that does
    (2026-11-21: loading_image_default_init's 2 words are world_segment_hit_cb's)."""
    if mc.SYMBOLS is None:
        mc.setup()
    text = open(path, errors="replace").read()
    if not any(re.search(rf"\b{n}\s*\(", text) for n in code_names().values()):
        return [(path, name, words)]
    with tempfile.TemporaryDirectory() as tmp:
        obj = os.path.join(tmp, "f.o")
        b = subprocess.run(["scripts/build.sh", path, obj], env=dict(os.environ, MATCH_BUILD="1"), capture_output=True)
        if b.returncode:
            return [(path, name, words)]
        known = set(mc.SYMBOLS.function) | set(code_names().values())
        rows = []
        for _, _, n in mc.Obj(obj).functions:
            if n in known:
                w = words_off(obj, n)
                if w:
                    rows.append((path, n, w))
    return rows or [(path, name, words)]


def file_of(name):
    """The src file that defines NAME: src/NAME.c, or the one whose text defines it."""
    path = os.path.join("src", name + ".c")
    if os.path.exists(path):
        return path
    hits = [f for f in glob.glob("src/*.c") if re.search(rf"^\w[\w \t\*]*\b{name}\s*\(", open(f, errors="replace").read(), re.M)]
    if len(hits) != 1:
        sys.exit(f"permute.py: {name}: no src/{name}.c, and {len(hits)} files define it")
    return hits[0]


def code_names():
    """{address: name} of the functions a header places with AT_FN (in another function's export range)."""
    lo, hi = mc.sc.CODE
    return {a: n for n, a in mc.SYMBOLS.ours.items() if lo <= a < hi and n not in mc.SYMBOLS.data}


def original(name):
    """(address, the original's words) of NAME: the range match_check.py compares, its jump-table cases included
    (match_check.range_end), up to the first AT_FN function inside it; for an AT_FN function (2026-11-21: a
    callback in another's range, like world_segment_hit_cb in loading_image_default_init's), its address up to
    the next function."""
    if mc.SYMBOLS is None:
        mc.setup()
    at_fn = code_names()
    if name in mc.SYMBOLS.function:
        addr = mc.SYMBOLS.function[name]
        end = mc.range_end(addr, name)
        count = mc.COUNTS.get(addr) or (end - addr) // 4
        if end != mc.SYMBOLS.end(addr):            # its jump-table cases follow its own return
            count = (end - addr) // 4
    elif name in at_fn.values():
        addr = mc.SYMBOLS.ours[name]
        end = mc.SYMBOLS.end(addr)
        count = (end - addr) // 4
    else:
        sys.exit(f"permute.py: {name}: not a function of the export, nor one a header places with AT_FN")
    inner = [a for a in at_fn if addr < a < addr + 4 * count]
    if inner:
        count = (min(inner) - addr) // 4
    return addr, mc.ORIG.words(addr, count)


def words_off(obj_path, name):
    """How many words of NAME in the object differ from the original's, as match_check.py's check counts them
    (0 also when ours is the start of the export's range and ends in a jump: a routine merged after it); None when
    the object doesn't define it."""
    _, target = original(name)
    obj = mc.Obj(obj_path)
    hit = [(v, z) for v, z, n in obj.functions if n == name]
    if not hit:
        return None
    v, z = hit[0]
    ours = obj.text_words(v, z)
    kinds = {(o - v) // 4: k for o, k, s in obj.relocs.get(".text", ()) if v <= o < v + z}
    bad = mc.compare(ours, kinds, target, len(target))[0]
    if bad:
        own = list(ours)
        while len(own) > 2 and own[-1] == 0 and not mc.is_jump(own[-2]):
            own.pop()
        k = len(own)
        ends = k >= 2 and (mc.is_jump(own[-2]) or (own[-2] >> 16) == 0x1000)
        if k < len(target) and ends and not mc.compare(own, kinds, target[:k], k)[0]:
            return 0
    return len(bad)


DEFINITION = re.compile(r"^.*\s+\**(\w+)\(.*\)\s*?{", re.M)


def one_function(source, name):
    """SOURCE (a preprocessed file) with every other function cut down to its declaration, as the permuter's
    strip_other_fns.py does it, but an inline one left whole. Without its body an inline helper is a call, and
    base.c is no longer the file's code: `screen59_input` was 8 words off by match_check.py and 55 by the judge
    (2026-11-10). An inline helper that every caller takes in leaves no code of its own in the object."""
    out, rest = "", source
    while True:
        m = DEFINITION.search(rest)
        if m is None:
            return out + rest
        depth, end = 1, m.end()
        while depth and end < len(rest):
            depth += {"{": 1, "}": -1}.get(rest[end], 0)
            end += 1
        if depth:
            sys.exit(f"permute.py: {name}: unbalanced braces after {m.group(1)}")
        if m.group(1) == name:
            out += "\n\n" + rest[:end] + "\n\n"
        elif re.search(r"\b(__inline__|__inline|inline)\b", m.group(0)):
            out += rest[:end]
        else:
            out += rest[:m.end() - 1].rstrip() + ";"
        rest = rest[end:]


def setup(name, start=None, src=None):
    """build/permuter/NAME/ as the permuter wants it; returns the directory. START: the text base.c is to have in
    place of the src file's (a try of an earlier run, to go on from; `batch --continue`). SRC: a C file to take
    the function from in place of src/ (`run --from`)."""
    src = src or file_of(name)
    d = os.path.join(WORK, name)
    os.makedirs(d, exist_ok=True)
    for old in glob.glob(os.path.join(d, "output-*")):
        shutil.rmtree(old)
    base = os.path.join(d, "base.c")
    cpp = one(os.path.join(TOOLS, "ee-gcc2.9-991111", "lib", "gcc-lib", "ee", "*", "cpp"))
    inc = ["-I" + os.environ["RLH_INCLUDE"]] if os.environ.get("RLH_INCLUDE") else []
    r = subprocess.run([cpp, "-lang-c", "-P"] + inc + ["-I" + os.path.join(REPO, "include"), "-D__GNUC__=2",
                        "-D__GNUC_MINOR__=9", "-D__mips__", "-D__R5900__", "-DMATCH_BUILD", src, "-o", base],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(f"permute.py: {src} doesn't preprocess: {r.stderr.strip()[-300:]}")
    with open(base) as f:
        text = one_function(f.read().replace("typedef bool Bool;", "typedef int Bool;"), name)
    with open(base, "w") as f:
        f.write(start if start is not None else text)
    addr, target = original(name)
    # a file built as C++ (rlh.h's BUILT_AS_CXX), as scripts/build.sh builds it
    with open(src, errors="replace") as f:
        cxx = re.search(r"^#define BUILT_AS_CXX\b", f.read(), re.M) is not None
    # SN Systems' build, the game's compiler (2026-12-24, research/lead/sn-compiler.md)
    wibo = os.path.join(TOOLS, "wibo")
    runner = wibo if os.access(wibo, os.X_OK) else "env " + " ".join(f"{k}={v}" for k, v in WINE.items()) + " wine"
    cc1 = runner + " " + one(os.path.join(TOOLS, "ee-gcc2.9-991111b", "lib", "gcc-lib", "ee", "*", "cc1plus.exe" if cxx else "cc1.exe"))
    # the permuter reads C: rlh.h's Bool is an int to it, and the compile makes it the bool it is
    lang = (dict(front="{ echo 'extern \"C\" {'; sed 's/^typedef int Bool;/typedef bool Bool;/' \"$1\"; echo '}'; } > \"$tmp/in.cc\"", unit="in.cc",
                 flags="-fno-exceptions -fno-rtti") if cxx else
            dict(front='cp "$1" "$tmp/in.i"', unit="in.i", flags="-Werror-implicit-function-declaration"))
    write_script(os.path.join(d, "compile-sn.sh"), COMPILE.format(
        cc1=cc1, **lang, prefix=WINE["WINEPREFIX"], run=runner, scratch=scratch_dir(name),
        sn=os.path.join(TOOLS, "ee-gcc2.95.2-273a", "lib", "gcc-lib", "ee", "2.95.2", "ps2eeas.exe")))
    write_script(os.path.join(d, "compile-fast.sh"), COMPILE_FAST.format(
        cc1=cc1, **lang, scratch=scratch_dir(name), sn_like=os.path.join(HERE, "sn_like.pl"), gas=os.path.join(TOOLS, "ee-gcc2.9-991111", "ee", "bin", "as")))
    # the -01 release's `as` leaves out the nop after an mtc1 to a partner register, as ps2eeas does, but differs
    # from it elsewhere: each is tried, and the search uses the first that gives ps2eeas's words for base.c
    # (2026-11-21, the 122 functions within 20 words: 91 agree with the first, 6 more with the second)
    write_script(os.path.join(d, "compile-fast01.sh"), COMPILE_FAST.format(
        cc1=cc1, **lang, scratch=scratch_dir(name), sn_like=os.path.join(HERE, "sn_like.pl"),
        gas=os.path.join(TOOLS, "ee-gcc2.9-991111-01", "ee", "bin", "as")))
    # not captured: the server stays up holding the pipe, and the wait for its end would never return
    subprocess.run(["wineserver", "-p"], env=dict(os.environ, **WINE), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    sn_obj = build(d, base, "compile-sn.sh")
    write_target(d, name, addr, target, target_relocations(sn_obj, name, target) if sn_obj else {})
    sn = function_words(sn_obj, name)
    kind = "sn"
    for fast in () if runner == wibo else ("fast", "fast01"):   # under wibo ps2eeas itself is as fast
        if sn is not None and function_words(build(d, base, f"compile-{fast}.sh"), name) == sn:
            kind = fast
            break
    shutil.copy(os.path.join(d, f"compile-{kind}.sh"), os.path.join(d, "compile.sh"))
    with open(os.path.join(d, "assembler"), "w") as f:
        f.write(kind + "\n")
    print(f"{name}: the search assembles with " + (f"GNU as ({kind})" if kind != "sn" else
          "ps2eeas (GNU as gives other words for base.c)"), flush=True)
    with open(os.path.join(d, "settings.toml"), "w") as f:
        f.write(f'func_name = "{name}"\ncompiler_type = "gcc"\n'
                'objdump_command = "mips-linux-gnu-objdump -drz -m mips:5900"\n')
    return d


def target_relocations(obj_path, name, target):
    """{index in TARGET: (relocation type, symbol, our word)}: base.c's relocations, at the original's instructions
    that line up with ours (scripts/adiff.py's alignment) and are the same instruction but for the relocated
    field. The target.o they go into shows each such instruction as the permuter shows ours, `jal NAME`,
    `%lo(NAME+N)`, so a try that gives the original's words scores 0 and --stop-on-zero ends the run there
    (2026-11-21: with bare words in target.o every call and global cost a few points in every try, and no run
    could stop early). The symbols are base.c's: `judge`, the verdict, never reads target.o."""
    import adiff
    obj = mc.Obj(obj_path)
    hit = [(v, z) for v, z, n in obj.functions if n == name]
    if not hit:
        return {}
    v, z = hit[0]
    ours = obj.text_words(v, z)
    rel = {(o - v) // 4: (k, sym) for o, k, sym in obj.relocs.get(".text", ()) if v <= o < v + z}
    od, td = adiff.cmp.dis_all(ours), adiff.cmp.dis_all(target)
    sm = adiff.difflib.SequenceMatcher(None, [adiff.shape(x) for x in od], [adiff.shape(x) for x in td],
                                       autojunk=False)
    out = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            continue
        for k in range(i2 - i1):
            i, j = i1 + k, j1 + k
            if i in rel:
                m = mc.MASK.get(rel[i][0], 0xFFFFFFFF)
                if (ours[i] & m) == (target[j] & m):
                    out[j] = (rel[i][0], rel[i][1], ours[i])
    return out


def write_target(d, name, addr, target, relocs):
    """target.s and target.o: the original's words, each one in RELOCS (target_relocations) with our relocated
    field and the relocation."""
    with open(os.path.join(d, "target.s"), "w") as f:
        f.write(f"# {name} {addr:#x}: the original's words; base.c's relocations where its instructions line up\n"
                f".set noreorder\n.text\n.globl {name}\n.type {name}, @function\n{name}:\n")
        for j, w in enumerate(target):
            if j in relocs:
                kind, sym, ours = relocs[j]
                m = mc.MASK.get(kind, 0xFFFFFFFF)
                f.write(f".reloc ., {kind}, {sym}\n")
                w = (w & m) | (ours & ~m & 0xFFFFFFFF)
            f.write(f".word {w:#010x}\n")
        f.write(f".size {name}, . - {name}\n")
    subprocess.run(["mips-linux-gnu-as", "-EL", "-o", os.path.join(d, "target.o"), os.path.join(d, "target.s")],
                   check=True, capture_output=True)


def scratch_dir(name):
    """Where NAME's compiles keep their files, in memory: the permuter is killed at the end of a run, and the
    compiles it was in the middle of leave theirs behind, so `run` removes this afterwards."""
    return f"/dev/shm/rlh-permute-{name}"


def write_script(path, text):
    with open(path, "w") as f:
        f.write(text)
    os.chmod(path, 0o755)


def build(d, source, script="compile-sn.sh"):
    """The object of SOURCE (a preprocessed file) by the directory's SCRIPT (by default the game's assembler,
    the verdict's), or None."""
    obj = os.path.join(d, "judge.o")
    if os.path.exists(obj):
        os.remove(obj)
    r = subprocess.run([os.path.join(d, script), source, "-o", obj], capture_output=True, text=True)
    return obj if r.returncode == 0 and os.path.exists(obj) else None


def function_words(obj_path, name):
    """NAME's words in the object with the fields a relocation fills masked out (match_check.py's MASK: the
    linker writes them, and GNU as and ps2eeas leave different addends there), or None."""
    if obj_path is None:
        return None
    obj = mc.Obj(obj_path)
    hit = [(v, z) for v, z, n in obj.functions if n == name]
    if not hit:
        return None
    v, z = hit[0]
    kinds = {(o - v) // 4: k for o, k, s in obj.relocs.get(".text", ()) if v <= o < v + z}
    return [w & mc.MASK.get(kinds.get(i), 0xFFFFFFFF) for i, w in enumerate(obj.text_words(v, z))]


def base_score(d):
    """The permuter's score of base.c (its --debug run), or None when it can't take the file."""
    r = subprocess.run([PYTHON, os.path.join(PERMUTER, "permuter.py"), "--debug", d], capture_output=True, text=True,
                       cwd=d)   # it writes debug_source.c where it runs
    m = re.search(r"base score = (\d+)", r.stdout + r.stderr, re.I) or re.search(r"score[^\d\n]*?(\d+)\s*$", r.stdout, re.M)
    if r.returncode or not m:
        with open(os.path.join(d, "debug.log"), "w") as f:
            f.write(r.stdout + r.stderr)
        return None
    return int(m.group(1))


def judge(name, quiet=False):
    """(words of base.c, best words, best try's directory or "", its permuter score or None)."""
    d = os.path.join(WORK, name)
    obj = build(d, os.path.join(d, "base.c"))
    before = words_off(obj, name) if obj else None
    tries = []
    for out in glob.glob(os.path.join(d, "output-*")):
        m = re.match(r"output-(\d+)-(\d+)$", os.path.basename(out))
        if m and os.path.exists(os.path.join(out, "source.c")):
            tries.append((int(m.group(1)), int(m.group(2)), out))
    best = (before, "", None)
    for score, _, out in sorted(tries)[:TOP]:
        obj = build(d, os.path.join(out, "source.c"))
        n = words_off(obj, name) if obj else None
        if not quiet:
            print(f"  {os.path.relpath(out, REPO)}: score {score}, " + ("doesn't build" if n is None else f"{n} words differ"))
        if n is not None and (best[0] is None or n < best[0]):
            best = (n, os.path.relpath(out, REPO), score)
    return before, best[0], best[1], best[2]


def run(name, seconds, threads, earlier=None, src=None):
    """Setup, the permuter for SECONDS, judge; the row for results.tsv. EARLIER: (the earlier row) to go on from its
    best try instead of the src file: the row's words_before stays the src file's."""
    from_try = None
    if earlier is not None:
        with open(os.path.join(REPO, earlier["best"], "source.c")) as f:
            from_try = f.read()
    d = setup(name, from_try, src)
    # not captured: the server stays up holding the pipe, and the wait for its end would never return
    subprocess.run(["wineserver", "-p"], env=dict(os.environ, **WINE), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)   # kept alive: 0.08 s an assemble, not 0.8
    score = base_score(d)
    row = {"name": name, "file": file_of(name), "score_base": score, "seconds": 0, "tries": "", "best": "",
           "assembler": open(os.path.join(d, "assembler")).read().strip()}
    if src:
        row["start"] = os.path.relpath(os.path.abspath(src), REPO)
    if score is None:
        obj = build(d, os.path.join(d, "base.c"))
        row.update(words_before="" if obj is None else words_off(obj, name), words_best="",
                   best="the permuter can't take the file: " + os.path.relpath(os.path.join(d, "debug.log"), REPO))
        shutil.rmtree(scratch_dir(name), ignore_errors=True)
        return row
    log = os.path.join(d, "permuter.log")
    start = time.time()
    global RUNNING
    with open(log, "w") as f:
        p = RUNNING = subprocess.Popen([PYTHON, os.path.join(PERMUTER, "permuter.py"), "-j", str(threads), "--better-only",
                              "--best-only", "--stop-on-zero", d], stdout=f, stderr=subprocess.STDOUT, start_new_session=True, cwd=d)
        try:
            p.wait(timeout=seconds)
        except subprocess.TimeoutExpired:
            # the tries it kept are on disk already; with its output in a file it doesn't end on an interrupt
            # (2026-11-10: 30 s of waiting each time), so it is killed
            os.killpg(p.pid, signal.SIGKILL)
            p.wait()
    RUNNING = None
    text = open(log, errors="replace").read()
    tries = re.findall(r"iteration (\d+)", text)
    before, best, where, best_score = judge(name, quiet=True)
    shutil.rmtree(scratch_dir(name), ignore_errors=True)
    if earlier is not None:
        row["start"] = f"the last run's best try ({before} words)"
        before = earlier["words_before"]
        if where == "":
            # nothing better: the last run's best (setup removed its directory) is kept as output-start
            best = earlier["words_best"]
            keep_dir = os.path.join(d, "output-start")
            os.makedirs(keep_dir, exist_ok=True)
            with open(os.path.join(keep_dir, "source.c"), "w") as f:
                f.write(from_try)
            where = os.path.relpath(keep_dir, REPO)
    row.update(words_before=before, words_best=best, score_best=best_score if best_score is not None else score,
               seconds=round(time.time() - start), tries=tries[-1] if tries else "", best=where)
    return row


def read_results():
    rows = {}
    if os.path.exists(RESULTS):
        with open(RESULTS) as f:
            head = f.readline().rstrip("\n").split("\t")
            for line in f:
                row = dict(zip(head, line.rstrip("\n").split("\t")))
                rows[row["name"]] = row
    return rows


def by_words(row):
    w = str(row.get("words_best", ""))
    return (int(w) if w.isdigit() else 10**9, row["name"])


def write_results(rows):
    os.makedirs(WORK, exist_ok=True)
    with open(RESULTS, "w") as f:
        f.write("\t".join(COLUMNS) + "\n")
        for row in sorted(rows.values(), key=by_words):
            f.write("\t".join(str(row.get(c, "") if row.get(c) is not None else "") for c in COLUMNS) + "\n")


def say(row):
    b, a = row.get("words_before"), row.get("words_best")
    if a in ("", None):
        return f"{row['name']}: {row['best']}"
    verdict = "WORDS MATCH" if str(a) == "0" else "closer" if str(a) != str(b) else "no closer"
    return (f"{row['name']}: {b} words differ before, {a} at best ({verdict}); score {row['score_base']} -> "
            f"{row['score_best']}; {row['tries']} tries in {row['seconds']} s" + (f"; {row['best']}" if row["best"] else ""))


def function_text(source, name):
    """NAME's definition in a try's source.c, in the permuter's formatting: the signature on one line, `{` and
    the closing `}` at the margin, everything between indented. None when it isn't found."""
    m = re.search(rf"^[^\n;{{}}]*\b{name}\([^;{{}}]*\)\n\{{\n.*?^\}}\n", source, re.M | re.S)
    return m.group(0) if m else None


def keep():
    rows = read_results()
    os.makedirs(TRIES, exist_ok=True)
    kept = 0
    for row in sorted(rows.values(), key=by_words):
        b, a, where = str(row.get("words_before", "")), str(row.get("words_best", "")), row.get("best", "")
        if not (a.isdigit() and b.isdigit() and int(a) < int(b) and where):
            continue
        source = os.path.join(REPO, where, "source.c")
        text = function_text(open(source).read(), row["name"]) if os.path.exists(source) else None
        if text is None:
            print(f"{row['name']}: its try isn't there any more ({where}): not kept")
            continue
        with open(os.path.join(TRIES, row["name"] + ".c"), "w") as f:
            f.write(f"/* {row['name']}: decomp-permuter's try ({time.strftime('%Y-%m-%d')}): {a} words differ from the "
                    f"original's, where {row['file']} has {b}.\n * Not a file for src/: the permuter's formatting and "
                    "names, no comments. The change it shows is made in the\n * src file by hand "
                    "(research/permuter/README.md). */\n" + text)
        kept += 1
    shutil.copyfile(RESULTS, KEPT)
    print(f"{kept} tries kept in research/permuter/tries/; the rows in research/permuter/results.tsv")
    return 0


def report():
    rows = sorted(read_results().values(), key=by_words)
    kinds = {"WORDS MATCH": [], "closer": [], "no closer": [], "not run": []}
    for row in rows:
        b, a = str(row.get("words_before", "")), str(row.get("words_best", ""))
        kinds["not run" if not a.isdigit() else "WORDS MATCH" if a == "0" else "closer" if a != b else "no closer"].append(row)
    print(f"{len(rows)} functions tried: {len(kinds['WORDS MATCH'])} with every word matching, {len(kinds['closer'])} "
          f"closer, {len(kinds['no closer'])} no closer, {len(kinds['not run'])} the permuter couldn't take")
    for kind in ("WORDS MATCH", "closer", "not run"):
        for row in kinds[kind]:
            print("  " + say(row))
    return 0


def main(argv):
    if not argv or argv[0] not in ("list", "setup", "run", "judge", "batch", "report", "keep"):
        sys.exit(__doc__)
    cmd, rest = argv[0], argv[1:]
    from_file = None
    if "--from" in rest:
        k = rest.index("--from")
        from_file = os.path.abspath(rest[k + 1])
        del rest[k:k + 2]
    opt = {"--seconds": 300, "-j": 20, "--within": 10**9}
    for o in list(opt):
        if o in rest:
            k = rest.index(o)
            opt[o] = int(rest[k + 1])
            del rest[k:k + 2]
    again = "--again" in rest
    go_on = "--continue" in rest
    every = "--all" in rest
    names = [a for a in rest if not a.startswith("--")]
    if not os.path.exists(PYTHON):
        sys.exit(f"permute.py: no decomp-permuter at {PERMUTER} (README.md, \"Setup\")")
    if cmd == "report":
        return report()
    if cmd == "keep":
        return keep()
    if cmd == "list":
        for f, n, w in unchecked(every):
            if w <= opt["--within"]:
                print(f"{w}\t{n}\t{f}")
    elif cmd == "setup":
        for n in names:
            d = setup(n)
            print(f"{os.path.relpath(d, REPO)}: the permuter's base score {base_score(d)}")
    elif cmd == "judge":
        for n in names:
            before, best, where, score = judge(n)
            print(f"{n}: {before} words differ before, {best} at best" + (f" ({where})" if where else ""))
    else:
        rows = read_results()
        signal.signal(signal.SIGTERM, stop)
        signal.signal(signal.SIGINT, stop)
        if cmd == "batch":
            if go_on:
                # the rows that came closer and didn't match, their best try still on disk, fewest words first
                names = [n for n, r in sorted(rows.items(), key=lambda kv: by_words(kv[1]))
                         if str(r.get("words_best", "")).isdigit() and str(r.get("words_before", "")).isdigit()
                         and 0 < int(r["words_best"]) < int(r["words_before"]) <= opt["--within"] and r.get("best")
                         and os.path.exists(os.path.join(REPO, r["best"], "source.c"))]
            else:
                names = [n for _, n, w in unchecked(every) if w <= opt["--within"] and (again or n not in rows)]
            print(f"{len(names)} functions, {opt['--seconds']} s each on {opt['-j']} threads: about "
                  f"{len(names) * (opt['--seconds'] + 20) / 3600:.1f} h", flush=True)
        for n in names:
            if from_file and len(names) != 1:
                sys.exit("permute.py run --from FILE: one NAME")
            try:
                row = run(n, opt["--seconds"], opt["-j"], rows[n] if go_on and cmd == "batch" else None, from_file)
            except SystemExit as e:
                if cmd != "batch":
                    raise
                # one function the permuter can't take (e.g. a name the export doesn't have) doesn't end a batch
                print(e, flush=True)
                continue
            rows[n] = row
            write_results(rows)
            print(say(row), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
