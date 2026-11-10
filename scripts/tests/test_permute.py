"""Tests of research/permuter/permute.py: a function set up for decomp-permuter, and the judge's count.

    RLH_DATA=... python3 -m unittest scripts/tests/test_permute.py

Needs the toolchain (`compilers/`), Wine and decomp-permuter (research/permuter/README.md, "Setup"); skipped
without them. The judge must count as match_check.py does: for a file's own code (base.c), the count on the file's
first line.
"""
import glob
import os
import re
import shutil
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if not (os.environ.get("RLH_ELF") or os.environ.get("RLH_DATA")):
    raise unittest.SkipTest("set RLH_DATA (or RLH_ELF) to run the permuter's tests")
sys.path.insert(0, os.path.join(REPO, "research", "permuter"))

import permute  # noqa: E402

if not os.path.exists(permute.PYTHON):
    raise unittest.SkipTest(f"no decomp-permuter at {permute.PERMUTER}")


def first_line_count(path):
    """The words the file's first line says differ; 0 for a MATCH."""
    line = open(path, errors="replace").readline()
    if "match_check.py: MATCH" in line:
        return 0
    return int(re.search(r"NO MATCH, (\d+) word", line).group(1))


class Setup(unittest.TestCase):
    def setUp(self):
        # a work directory of the test's own: setup() clears a function's earlier tries, and a batch's are kept
        work, permute.WORK = permute.WORK, tempfile.mkdtemp(suffix=".permute-test")
        self.addCleanup(setattr, permute, "WORK", work)
        self.addCleanup(shutil.rmtree, permute.WORK, True)

    def directory(self, name):
        return permute.setup(name)

    def judged(self, name):
        d = self.directory(name)
        for f in ("base.c", "target.o", "compile.sh", "settings.toml"):
            self.assertTrue(os.path.exists(os.path.join(d, f)), f)
        self.assertNotIn("#include", open(os.path.join(d, "base.c")).read())   # preprocessed
        obj = permute.build(d, os.path.join(d, "base.c"))
        self.assertIsNotNone(obj, "base.c builds with compile.sh")
        self.assertEqual([n for _, _, n in permute.mc.Obj(obj).functions], [name], "one function left in base.c")
        return permute.words_off(obj, name)

    def test_a_matching_file_s_base_has_no_word_off(self):
        self.assertEqual(first_line_count(os.path.join(REPO, "src", "rw_file_close.c")), 0)
        self.assertEqual(self.judged("rw_file_close"), 0)

    def test_an_unchecked_file_s_base_counts_as_its_first_line_says(self):
        files = sorted(f for f in glob.glob(os.path.join(REPO, "src", "*.c"))
                       if "UNCHECKED (match_check.py" in open(f, errors="replace").readline())
        if not files:
            self.skipTest("no UNCHECKED file left")
        src = files[0]
        name = os.path.basename(src)[:-2]
        self.assertEqual(self.judged(name), first_line_count(src))

    def test_the_permuter_takes_the_setup(self):
        self.assertIsNotNone(permute.base_score(self.directory("rw_file_close")))


if __name__ == "__main__":
    unittest.main()
