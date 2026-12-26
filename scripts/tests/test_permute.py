"""Tests of scripts/permuter/permute.py: a function set up for decomp-permuter, and the judge's count.

    RLH_DATA=... python3 -m unittest scripts/tests/test_permute.py

Needs the toolchain (`compilers/`), Wine and decomp-permuter (scripts/permuter/README.md, "Setup"); skipped
without them. The judge must count as match_check.py does: for a file's own code (base.c), the count on the file's
first line.
"""
import glob
import os
import re
import shutil
import sys
import subprocess
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if not (os.environ.get("RLH_ELF") or os.environ.get("RLH_DATA")):
    raise unittest.SkipTest("set RLH_DATA (or RLH_ELF) to run the permuter's tests")
sys.path.insert(0, os.path.join(REPO, "scripts", "permuter"))

import permute  # noqa: E402

if not os.path.exists(permute.PYTHON):
    raise unittest.SkipTest(f"no decomp-permuter at {permute.PERMUTER}")


def first_line_count(path):
    """The words the file's first line says differ; 0 for a MATCH."""
    with open(path, errors="replace") as f:
        line = f.readline()
    if "match_check.py: MATCH" in line:
        return 0
    m = re.search(r"NO MATCH, (\d+) word", line)
    return int(m.group(1)) if m else 0       # a file that matches says nothing


class Setup(unittest.TestCase):
    def setUp(self):
        # a work directory of the test's own: setup() clears a function's earlier tries, and a batch's are kept
        work, permute.WORK = permute.WORK, tempfile.mkdtemp(suffix=".permute-test")
        self.addCleanup(setattr, permute, "WORK", work)
        self.addCleanup(shutil.rmtree, permute.WORK, True)

    def directory(self, name):
        self.addCleanup(shutil.rmtree, permute.scratch_dir(name), True)
        return permute.setup(name)

    def judged(self, name):
        d = self.directory(name)
        for f in ("base.c", "target.o", "compile.sh", "settings.toml"):
            self.assertTrue(os.path.exists(os.path.join(d, f)), f)
        with open(os.path.join(d, "base.c")) as f:
            self.assertNotIn("#include", f.read())   # preprocessed
        obj = permute.build(d, os.path.join(d, "base.c"))
        self.assertIsNotNone(obj, "base.c builds with compile.sh")
        self.assertEqual([n for _, _, n in permute.mc.Obj(obj).functions], [name], "one function left in base.c")
        return permute.words_off(obj, name)

    def test_a_matching_file_s_base_has_no_word_off(self):
        self.assertEqual(first_line_count(os.path.join(REPO, "src", "rw_file_close.c")), 0)
        self.assertEqual(self.judged("rw_file_close"), 0)

    def test_an_unchecked_file_s_base_counts_as_its_first_line_says(self):
        files = []
        for f in sorted(glob.glob(os.path.join(REPO, "src", "*.c"))):
            with open(f, errors="replace") as fh:
                if "UNCHECKED (match_check.py" in fh.readline():
                    files.append(f)
        if not files:
            self.skipTest("no UNCHECKED file left")
        src = files[0]
        name = os.path.basename(src)[:-2]
        self.assertEqual(self.judged(name), first_line_count(src))

    def test_the_permuter_takes_the_setup(self):
        self.assertIsNotNone(permute.base_score(self.directory("rw_file_close")))


SN_CASES = """\t.text
\t.globl\tf
\t.ent\tf
f:
\tlw\t$2,small_global
\tsw\t$2,big_global
\t.set\tnoreorder
\t.set\tnomacro
\tbeq\t$3,$0,$L1
\tsw\t$2,small_global
\t.set\tmacro
\t.set\treorder
\tli.s\t$f0,1.00000000000000000000e0
\tli.s\t$f1,5.00000007450580596924e-2
\tli.s\t$f2,0.00000000000000000000e0
\tli.s\t$f3,-1.00000000000000000000e0
$L1:
\tj\t$31
\t.end\tf
\t.extern\tsmall_global,4
\t.extern\tbig_global,16
"""


class FastAssembler(unittest.TestCase):
    """sn_like.pl and GNU as give ps2eeas's words for what it rewrites (the permuter's fast search, 2026-11-13).
    The `.extern` lines come last, as the compiler writes them."""

    def test_the_rewritten_cases_assemble_to_the_game_s_words(self):
        tmp = tempfile.mkdtemp(suffix=".permute-test")
        self.addCleanup(shutil.rmtree, tmp, True)
        src = os.path.join(tmp, "in.s")
        with open(src, "w") as f:
            f.write(SN_CASES)
        sn = permute.one(os.path.join(permute.TOOLS, "ee-gcc2.95.2-273a", "lib", "gcc-lib", "ee", "2.95.2", "ps2eeas.exe"))
        gas = os.path.join(permute.TOOLS, "ee-gcc2.9-991111", "ee", "bin", "as")
        wibo = os.path.join(permute.TOOLS, "wibo")
        runner = wibo if os.access(wibo, os.X_OK) else "wine"
        # no pipe: Wine's own background processes would keep it open and the wait would never end (2026-12-25)
        subprocess.run([runner, sn, "-G8", "-o", os.path.join(tmp, "sn.o"), src], env=dict(os.environ, **permute.WINE),
                       stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
        with open(os.path.join(tmp, "g.s"), "w") as f:
            subprocess.run(["perl", os.path.join(REPO, "scripts", "permuter", "sn_like.pl"), src], stdout=f, check=True)
        subprocess.run([gas, "-G8", "-o", os.path.join(tmp, "gnu.o"), os.path.join(tmp, "g.s")], capture_output=True,
                       check=True)
        words = [permute.function_words(os.path.join(tmp, o), "f") for o in ("sn.o", "gnu.o")]
        self.assertIsNotNone(words[0])
        self.assertEqual(words[0], words[1])


if __name__ == "__main__":
    unittest.main()
