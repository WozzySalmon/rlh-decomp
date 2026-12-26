"""Tests of match_check.py: the byte-for-byte checker.

    RLH_DATA=... python3 -m unittest scripts/tests/test_match_check.py

A file that matches is a MATCH; a wrong OWN address is a WRONG ADDRESS though every word matches; a changed
instruction is NO MATCH; every entry of a jump table is compared; a constant table's trailing zero element is compared; and the match build's assembler
(SN's ps2eeas) has the game's delay-slot rule.
Needs the toolchain (`compilers/`) and Wine.
"""
import multiprocessing
import os
import re
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPTS = os.path.dirname(HERE)
sys.path.insert(0, SCRIPTS)
if not (os.environ.get("RLH_ELF") or os.environ.get("RLH_DATA")):
    raise unittest.SkipTest("set RLH_DATA (or RLH_ELF) to run the match checker's tests")

import match_check as mc  # noqa: E402
import swap_check as sc  # noqa: E402

SCREEN05 = os.path.join(HERE, "fixtures", "screen05_enter.c")
LOADING_IMAGE = os.path.join(os.path.dirname(SCRIPTS), "src", "loading_image.c")
HUD_HEALTH = os.path.join(os.path.dirname(SCRIPTS), "src", "hud_health_draw.c")


def variant(old, new, work):
    with open(SCREEN05) as f:
        text = f.read()
    assert old in text, old
    out = os.path.join(work, "screen05_enter.c")
    with open(out, "w") as f:
        f.write(text.replace(old, new, 1))
    return out


class Declarations(unittest.TestCase):
    def test_at_abs_is_an_address(self):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, "a.h"), "w") as f:
                f.write("extern float far_float AT_ABS(0x40f680);\nextern int near AT(0x10);\n")
            self.assertEqual(sc.header_addresses(d), {"far_float": 0x40f680, "near": 0x10})

    def test_own_belongs_in_the_file(self):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, "a.h"), "w") as f:
                f.write("OWN(0x40fd04, int toggle);\n")
            with self.assertRaises(SystemExit):
                sc.header_addresses(d)

    def test_own_addresses(self):
        self.assertEqual(sc.own_addresses(SCREEN05), {"subtitles_on": 0x40fd04})


class DataItems(unittest.TestCase):
    def test_layout(self):
        class O: symbols = [(".sdata", 4, 4, "b", True)]
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "a.s")
            with open(p, "w") as f:
                f.write('\t.sdata\n\t.align\t2\na:\n\t.ascii\t"%d\\000"\n\t.align\t2\nb:\n\t.word\t0\n'
                        '\t.rdata\n\t.align\t3\n$LC0:\n\t.word\t48\n\t.word\t0\n\t.text\n\tnop\n')
            self.assertEqual(mc.data_items(p, O), {".sdata": [(0, 3), (4, 8)], ".rodata": [(0, 8)]})
            O.symbols = [(".sdata", 8, 4, "b", True)]
            self.assertIsNone(mc.data_items(p, O))


class Verdicts(unittest.TestCase):
    def test_match(self):
        ok, lines = mc.check((SCREEN05, False))
        self.assertTrue(ok, lines)
        self.assertIn("MATCH (5 words, 2 addresses right", lines[0])

    def test_wrong_own_address(self):
        with tempfile.TemporaryDirectory() as work:
            # 0x40fd06, inside the toggle word: an address no header or file will name (0x40fd08 is now named)
            ok, lines = mc.check((variant("OWN(0x40fd04,", "OWN(0x40fd06,", work), False))
        self.assertFalse(ok)
        self.assertIn("WRONG ADDRESS", lines[0])
        self.assertIn("ours 0x40fd06, original 0x40fd04", "\n".join(lines))

    def test_changed_instruction(self):
        with tempfile.TemporaryDirectory() as work:
            ok, lines = mc.check((variant("subtitles_on ^ 1", "subtitles_on ^ 2", work), False))
        self.assertFalse(ok)
        self.assertIn("NO MATCH", lines[0])

    def test_trailing_zero_of_a_table(self):
        # 2026-11-21: the read-only compare stopped at our data's last non-zero byte, so { 48, 255, 0, 0 } in place
        # of the original's { 48, 255, 0, 64 } was a MATCH
        with tempfile.TemporaryDirectory() as work, open(HUD_HEALTH) as f:
            text = f.read()
            assert "{ 48, 255, 0, 64 }" in text
            bad = os.path.join(work, "hud_health_draw.c")
            with open(bad, "w") as g:
                g.write(text.replace("{ 48, 255, 0, 64 }", "{ 48, 255, 0, 0 }"))
            ok, lines = mc.check((bad, False))
        self.assertFalse(ok)
        self.assertIn("WRONG ADDRESS", lines[0])

    def test_every_entry_of_a_jump_table(self):
        with open(LOADING_IMAGE) as f:
            text = f.read()
        self.assertIn("case 25:", text)
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, "loading_image.c")
            with open(p, "w") as f:
                f.write(text.replace("case 25:", "case 26:"))      # the same words, another table
            ok, lines = mc.check((p, False))
        self.assertFalse(ok, lines)
        self.assertIn("WRONG ADDRESS", lines[0])

    def test_a_routine_left_out(self):
        """A second routine of the file's own that has grown past its place is a failure, not left out of the compare."""
        path = os.path.join(os.path.dirname(SCRIPTS), "src", "anim_compressed_key_add.c")
        with open(path) as f:
            text = f.read()
        self.assertIn("    volatile KeyBlend v;", text)
        with tempfile.TemporaryDirectory() as work:
            out = os.path.join(work, "anim_compressed_key_add.c")
            with open(out, "w") as f:
                f.write(text.replace("    volatile KeyBlend v;", "    KeyBlend v;"))
            ok, lines = mc.check((out, False))
        self.assertFalse(ok, lines)
        self.assertTrue(any("anim_compressed_key_blend: NO MATCH" in l for l in lines), lines)

    def test_a_name_twice(self):
        with tempfile.TemporaryDirectory() as work:
            ok, lines = mc.check((variant("OWN(0x40fd04,", "OWN(0x2ef960,", work), False))
        self.assertFalse(ok)
        self.assertIn("which is already named", lines[0])


def matches(job):
    """Whether the file matches, built as its line says or (as_c) as plain C; run in a worker process of its own."""
    path, as_c = job
    if as_c:
        os.environ["RLH_AS_C"] = "1"
    try:
        return mc.check((path, False))[0]
    finally:
        os.environ.pop("RLH_AS_C", None)


class BuiltAsCxx(unittest.TestCase):
    """rlh.h's BUILT_AS_CXX is only for a function that matches as C++ and doesn't as C (the owner, 2026-12-23)."""
    def test_each_one_needs_it(self):
        src = os.path.join(os.path.dirname(SCRIPTS), "src")
        marked = []
        for name in sorted(os.listdir(src)):
            with open(os.path.join(src, name), errors="replace") as f:
                if re.search(r"^#define BUILT_AS_CXX\b", f.read(), re.M):
                    marked.append(os.path.join(src, name))
        self.assertTrue(marked)
        with multiprocessing.Pool(8) as pool:
            as_cxx = pool.map(matches, [(path, False) for path in marked], chunksize=1)
            as_c = pool.map(matches, [(path, True) for path in marked], chunksize=1)
        for path, cxx, c in zip(marked, as_cxx, as_c):
            with self.subTest(os.path.basename(path)):
                self.assertTrue(cxx, "matches as C++")
                self.assertFalse(c, "matches as C too: take the line out")


class Assembler(unittest.TestCase):
    """The match build's assembler is the game's: another file's small global gp-relative in a delay slot,
    absolute elsewhere (research/matching-run/README.md, "The assembler")."""
    def test_delay_slot(self):
        import subprocess
        with tempfile.TemporaryDirectory() as work:
            c, o = os.path.join(work, "ds.c"), os.path.join(work, "ds.o")
            with open(c, "w") as f:
                f.write("extern int x;\nextern int y;\nint f(void) { return x; }\nvoid g(int v) { y = v; x = v + 1; }\n")
            r = subprocess.run([os.path.join(SCRIPTS, "build.sh"), c, o], capture_output=True, text=True,
                               env=dict(os.environ, MATCH_BUILD="1"))
            self.assertEqual(r.returncode, 0, r.stderr)
            text = subprocess.run(["mips-linux-gnu-objdump", "-dr", "-EL", o], capture_output=True, text=True).stdout
        self.assertRegex(text, r"jr\s+ra\n\s+[0-9a-f]+:\s+\S+\s+lw\s+v0,0\(gp\)")   # x in the delay slot
        self.assertIn("R_MIPS_HI16\ty", text)                                      # y outside it: absolute


if __name__ == "__main__":
    unittest.main()
