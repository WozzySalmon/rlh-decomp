"""Tests of gate.py's trees: a checkout of its own for each helper, and its work brought back.

    python3 -m unittest scripts/tests/test_gate_trees.py

Runs gate.py's `tree`, `collect` and `drop` in a small git repository made for the test (a copy of gate.py and
verdict.py, two headers, two src files): no game files, no toolchain.
"""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))

HEADER = "".join(f"int field_{i};\n" for i in range(12))


def sh(cwd, *cmd):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    if r.returncode:
        raise AssertionError(f"{' '.join(cmd)}: {r.stdout}{r.stderr}")
    return r.stdout


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


class Trees(unittest.TestCase):
    def setUp(self):
        self.work = tempfile.mkdtemp(suffix=".gate-trees")
        self.addCleanup(shutil.rmtree, self.work, True)
        self.main = os.path.join(self.work, "main")
        for src in ("research/matching-run/gate.py", "scripts/verdict.py"):
            os.makedirs(os.path.dirname(os.path.join(self.main, src)), exist_ok=True)
            shutil.copy(os.path.join(REPO, src), os.path.join(self.main, src))
        write(os.path.join(self.main, "include/a.h"), HEADER)
        write(os.path.join(self.main, "src/one.c"), "/* one 0x100000: returns 1. */\nint one(void) { return 1; }\n")
        write(os.path.join(self.main, "src/two.c"), "/* two 0x100010: returns 2. */\nint two(void) { return 2; }\n")
        write(os.path.join(self.main, ".gitignore"), "/build/\n/compilers/\n__pycache__/\n")
        os.makedirs(os.path.join(self.main, "compilers", "gcc"))    # not tracked: a tree gets a link to it
        sh(self.main, "git", "init", "-q", "-b", "main")
        sh(self.main, "git", "add", "-A")
        sh(self.main, "git", "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "start")

    def gate(self, *args, fails=False):
        r = subprocess.run([sys.executable, "research/matching-run/gate.py"] + list(args), cwd=self.main,
                           capture_output=True, text=True)
        self.assertEqual(r.returncode != 0, fails, r.stdout + r.stderr)
        return r.stdout + r.stderr

    def tree(self, name):
        return os.path.join(self.main, "build", "trees", name)

    def read(self, rel):
        with open(os.path.join(self.main, rel)) as f:
            return f.read()

    def test_a_tree_is_a_checkout_with_the_toolchain_linked_in(self):
        out = self.gate("tree", "105", "106")
        self.assertEqual(out.split(), [self.tree("105"), self.tree("106")])
        self.assertTrue(os.path.isfile(os.path.join(self.tree("105"), "src", "one.c")))
        self.assertTrue(os.path.isdir(os.path.join(self.tree("105"), "compilers", "gcc")))
        self.assertTrue(os.path.islink(os.path.join(self.tree("105"), "compilers")))
        self.assertEqual(sh(self.tree("105"), "git", "status", "--porcelain"), "")      # the link doesn't show
        self.assertEqual(sh(self.main, "git", "status", "--porcelain"), "")
        self.assertIn("is there already", self.gate("tree", "105", fails=True))
        self.assertIn("run it in the main checkout", subprocess.run(
            [sys.executable, "research/matching-run/gate.py", "tree", "x"], cwd=self.tree("105"),
            capture_output=True, text=True).stderr)

    def test_collect_takes_each_tree_s_work_and_removes_it(self):
        self.gate("tree", "105", "106")
        write(os.path.join(self.tree("105"), "src/one.c"), "/* one 0x100000: returns 1. */\nint one(void) { return 1 + 0; }\n")
        write(os.path.join(self.tree("105"), "research/results/105.md"), "# batch 105\n")
        write(os.path.join(self.tree("105"), "build/pass2/105/one.c.orig"), "scratch\n")
        write(os.path.join(self.tree("105"), "build/other/one.o"), "an object\n")
        write(os.path.join(self.tree("106"), "src/two.c"), "/* two 0x100010: returns 2. */\nint two(void) { return 1 + 1; }\n")
        out = self.gate("collect")
        self.assertIn("105: 2 taken", out)
        self.assertIn("106: 1 taken", out)
        self.assertIn("1 + 0", self.read("src/one.c"))
        self.assertIn("1 + 1", self.read("src/two.c"))
        self.assertEqual(self.read("research/results/105.md"), "# batch 105\n")
        self.assertEqual(self.read("build/pass2/105/one.c.orig"), "scratch\n")
        self.assertFalse(os.path.exists(os.path.join(self.main, "build", "other")))
        self.assertEqual(os.listdir(os.path.join(self.main, "build", "trees")), [])
        self.assertEqual(sh(self.main, "git", "worktree", "list").count("\n"), 1)
        self.assertEqual(sorted(sh(self.main, "git", "status", "--porcelain").split()),
                         ["??", "M", "M", "research/results/", "src/one.c", "src/two.c"])

    def test_two_trees_changes_to_one_header_are_merged(self):
        self.gate("tree", "a", "b")
        write(os.path.join(self.tree("a"), "include/a.h"), HEADER.replace("int field_1;", "float field_1;"))
        write(os.path.join(self.tree("b"), "include/a.h"), HEADER.replace("int field_10;", "char field_10;"))
        out = self.gate("collect")
        self.assertIn("b: 0 taken, 1 merged with a change made here", out)
        self.assertEqual(self.read("include/a.h"),
                         HEADER.replace("int field_1;", "float field_1;").replace("int field_10;", "char field_10;"))

    def test_two_trees_additions_at_one_spot_are_both_kept(self):
        self.gate("tree", "a", "b")
        write(os.path.join(self.tree("a"), "include/a.h"), HEADER.replace("int field_5;", "int field_5;\nint added_a;"))
        write(os.path.join(self.tree("b"), "include/a.h"), HEADER.replace("int field_5;", "int field_5;\nint added_b;"))
        out = self.gate("collect")
        self.assertIn("additions at the same spot as another tree's, both kept", out)
        merged = self.read("include/a.h")
        self.assertIn("int added_a;", merged)
        self.assertIn("int added_b;", merged)
        self.assertEqual(merged.count("int field_5;"), 1)

    def test_what_can_t_be_taken_is_kept_and_said(self):
        self.gate("tree", "a", "b", "c")
        write(os.path.join(self.tree("a"), "include/a.h"), HEADER.replace("int field_5;", "float field_5;"))
        write(os.path.join(self.tree("b"), "include/a.h"), HEADER.replace("int field_5;", "char field_5;"))
        write(os.path.join(self.tree("b"), "src/two.c"), "/* two 0x100010: returns 2. */\nint two(void) { return 4 / 2; }\n")
        os.remove(os.path.join(self.tree("c"), "src/one.c"))
        out = self.gate("collect", fails=True)
        self.assertIn("NOT TAKEN  include/a.h: its change conflicts", out)
        self.assertIn("NOT TAKEN  src/one.c: deleted in the tree", out)
        self.assertIn("float field_5;", self.read("include/a.h"))                       # the first tree's stays
        self.assertIn("char field_5;", self.read("build/gate/collect/b/include/a.h"))   # the second's is kept
        self.assertIn("4 / 2", self.read("src/two.c"))                                  # the rest of b is taken
        self.assertTrue(os.path.exists(os.path.join(self.main, "src", "one.c")))
        self.assertEqual(os.listdir(os.path.join(self.main, "build", "trees")), [])

    def test_a_helper_s_commit_is_taken_as_its_work(self):
        self.gate("tree", "a")
        write(os.path.join(self.tree("a"), "src/one.c"), "/* one 0x100000: returns 1. */\nint one(void) { return 3 - 2; }\n")
        sh(self.tree("a"), "git", "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "mine")
        out = self.gate("collect")
        self.assertIn("WARN a: its helper committed", out)
        self.assertIn("3 - 2", self.read("src/one.c"))

    def test_drop_takes_nothing(self):
        self.gate("tree", "a")
        write(os.path.join(self.tree("a"), "src/one.c"), "broken\n")
        self.assertIn("removed, nothing taken", self.gate("drop", "a"))
        self.assertIn("return 1;", self.read("src/one.c"))
        self.assertEqual(os.listdir(os.path.join(self.main, "build", "trees")), [])
        self.assertIn("no tree build/trees/a", self.gate("collect", "a", fails=True))


if __name__ == "__main__":
    unittest.main()
