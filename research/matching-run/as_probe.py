"""as_probe.py ASSEMBLER [SRC ...]: how close an EE assembler comes to the game's (2026-11-08; the game's is SN
Systems' ps2eeas, which the match build now uses: research/matching-run/README.md, "The assembler").

Builds each SRC (default: every src/ file of the matching trial and run, whose first line names match_check.py) in
the match build with our compiler, assembles the compiler's output with ASSEMBLER instead of ours (a .exe runs
under Wine, as scripts/cc.sh runs one), and compares each function's words with the original's, strictly (no nop
tolerated). Prints how many match with ours and with ASSEMBLER, the files where the two differ, and the
delay-slot test: the game reaches another file's small global gp-relative in a branch delay slot and absolute
elsewhere; ps2eeas passes it, all nine GNU assemblers we tried fail it. "Ours" below is the normal build's GNU one.

    RLH_DATA=... python3 research/matching-run/as_probe.py /path/to/ee/bin/as
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import match_check as mc  # noqa: E402

OURS = os.path.join(ROOT, "compilers", "ee-gcc2.9-991111", "ee", "bin", "as")
DELAY_SLOT_C = "extern int x;\nextern int y;\nint f(void) { return x; }\nvoid g(int v) { y = v; x = v + 1; }\n"


def assemble(asm, s, o):
    env = dict(os.environ, WINEPREFIX=os.path.join(ROOT, "wineprefix32"), WINEDEBUG="-all", WINEARCH="win32")
    sn = os.path.basename(asm).lower().startswith("ps2eeas")      # SN Systems' assembler: its own options
    cmd = (["wine"] if asm.lower().endswith(".exe") else []) + [asm, "-G0"] + ([] if sn else ["-EL", "-mabi=eabi"]) + ["-o", o, s]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    return r.returncode == 0 and os.path.exists(o), "Warning" in r.stderr or "Error" in r.stderr


def differing(o):
    """{function: words differing} of an object's export-named functions."""
    obj = mc.Obj(o)
    out = {}
    for v, z, n in obj.functions:
        if n in mc.SYMBOLS.function:
            a = mc.SYMBOLS.function[n]
            c = mc.COUNTS.get(a) or (mc.SYMBOLS.end(a) - a) // 4
            kinds = {(off - v) // 4: k for off, k, _ in obj.relocs.get(".text", ()) if v <= off < v + z}
            out[n] = len(mc.compare(obj.text_words(v, z), kinds, mc.ORIG.words(a, c), c)[0])
    return out


def score(asm, sources, work):
    res = {}
    for s in sources:
        o = os.path.join(work, "probe.o")
        ok, warned = assemble(asm, s, o)
        res[s] = "warns" if warned or not ok else differing(o)
        if os.path.exists(o):
            os.remove(o)
    return res


def delay_slot(asm, work):
    c, s, o = (os.path.join(work, "ds" + e) for e in (".c", ".s", ".o"))
    with open(c, "w") as f:
        f.write(DELAY_SLOT_C)
    subprocess.run([os.path.join(ROOT, "scripts", "build.sh"), c, o], capture_output=True, env=dict(os.environ, MATCH_BUILD="1"))
    ok, warned = assemble(asm, s, o)
    if not ok:
        return "fails to assemble"
    text = subprocess.run(["mips-linux-gnu-objdump", "-dr", "-EL", o], capture_output=True, text=True).stdout
    gp_in_slot = bool(re.search(r"jr\s+ra\n\s+[0-9a-f]+:\s+\S+\s+lw\s+v0,\S*\(gp\)", text))
    absolute_else = "R_MIPS_HI16\ty" in text
    return "PASS" if gp_in_slot and absolute_else else "fail" + (" (warns)" if warned else "")


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    asm = os.path.abspath(sys.argv[1])
    srcs = sys.argv[2:] or sorted(f for f in glob.glob(os.path.join(ROOT, "src", "*.c"))
                                  if "match_check.py:" in open(f).readline())
    mc.setup()
    with tempfile.TemporaryDirectory() as work:
        sources = []
        for f in srcs:
            b = os.path.splitext(os.path.basename(f))[0]
            subprocess.run([os.path.join(ROOT, "scripts", "build.sh"), f, os.path.join(work, b + ".o")],
                           capture_output=True, env=dict(os.environ, MATCH_BUILD="1"))
            if os.path.exists(os.path.join(work, b + ".s")):
                sources.append(os.path.join(work, b + ".s"))
        out = os.path.join(work, "out")
        os.mkdir(out)
        mine, theirs = score(OURS, sources, out), score(asm, sources, out)
        whole = lambda r: sum(1 for v in r.values() if isinstance(v, dict) and v and not any(v.values()))
        print(f"{len(sources)} files: {whole(mine)} match with ours, {whole(theirs)} with {asm}")
        for s in sources:
            if mine[s] != theirs[s]:
                print(f"  {os.path.basename(s)[:-2]}: ours {mine[s]}, theirs {theirs[s]}")
        print("delay-slot test:", delay_slot(asm, out))


if __name__ == "__main__":
    main()
