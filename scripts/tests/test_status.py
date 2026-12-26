"""Tests of status.py: a function's state from what match_check.py and the coverage map say, and the table.

    python3 -m unittest scripts/tests/test_status.py

No game files and no toolchain: the states and the Markdown are made from rows written here.
"""
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

import status  # noqa: E402


def cov(instructions=10, ran=10, branches=2, both_ways=2):
    return {"instructions": instructions, "ran": ran, "branches": branches, "both_ways": both_ways}


class State(unittest.TestCase):
    def test_a_match_is_proven_whatever_the_replays_run(self):
        self.assertEqual(status.state(cov(ran=0), ("src/a.c", "MATCH", 0), "MATCH", False), "match")
        self.assertEqual(status.state(cov(ran=3), ("src/a.c", "MATCH", 0), None, False), "match")

    def test_a_match_with_a_compiler_trick_is_forced(self):
        self.assertEqual(status.state(cov(), ("src/a.c", "MATCH", 0), None, False, True), "match-forced")
        self.assertEqual(status.state(cov(ran=9), ("src/a.c", "NO MATCH", 3), None, False, True), "replays-part")

    def test_which_code_is_a_trick(self):
        cases = {
            "void f(void) { *(volatile int *)&flag = 0; }": True,          # a volatile view steers the order
            "int f(void) { return *(volatile int *)&p->state; }": True,
            "void f(void) { while (*(volatile int *)&flag == 0) ; }": False,   # a busy-wait needs it
            "int f(void) { return *(volatile int *)0x10003000; }": False,     # a hardware register
            "/* a *(volatile int *)&x view */ int f(void) { return x; }": False,
            "void f(void) { register int a asm(\"$5\"); }": True,
            "void f(void) { int a; a = 1; }": False,
        }
        for code, trick in cases.items():
            with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as f:
                f.write(code + "\n")
            try:
                self.assertEqual(status.forced(f.name), trick, code)
            finally:
                os.unlink(f.name)

    def test_replays_prove_a_function_only_when_they_run_all_of_it(self):
        no_match = ("src/a.c", "NO MATCH", 7)
        self.assertEqual(status.state(cov(), no_match, None, False), "replays-all")
        self.assertEqual(status.state(cov(ran=9), no_match, None, False), "replays-part")
        self.assertEqual(status.state(cov(both_ways=1), no_match, None, False), "replays-part")

    def test_every_word_matching_with_a_wrong_address_is_no_match(self):
        self.assertEqual(status.state(cov(ran=9), ("src/a.c", "WRONG ADDRESS", 0), None, False), "replays-part")

    def test_no_check_holds(self):
        no_match = ("src/a.c", "NO MATCH", 7)
        self.assertEqual(status.state(cov(ran=0), no_match, None, False), "unchecked")        # the replays never reach it
        self.assertEqual(status.state(cov(), no_match, "NO MATCH", False), "unchecked")       # its first line: UNCHECKED

    def test_no_file(self):
        self.assertEqual(status.state(cov(), None, None, False), "missing")
        self.assertEqual(status.state(cov(), None, None, True), "inside")


def row(name, state, nbytes=100, words="", ran=10, cited="", part="gameplay"):
    return {"address": "0x100000", "name": name, "bytes": nbytes, "state": state, "file": f"src/{name}.c",
            "match_check": "", "words_differ": words, "instructions": 10, "ran": ran, "branches": 2, "both_ways": 1,
            "cited": cited, "part": part}


class Forced(unittest.TestCase):
    def test_the_tricks(self):
        for text in ['    register int x asm("$5");', '    register float w __asm__("$f0");',
                     '    __asm__ __volatile__("" ::: "memory");', '    __asm__("" : "=r"(pa) : "0"(t));',
                     '    __asm__ __volatile__("move %0, %1" : "=r"(t) : "r"(pos));',
                     '    __asm__ __volatile__("move $21, %0\\n\\tmove $22, %1" : : "r"(a), "r"(b));',
                     '    __asm__ __volatile__("mov.s %0, $f20" : "=f"(inner));']:
            self.assertTrue(status.FORCED.search(text), text)
        self.assertTrue(status.VOLATILE_LOCAL.search('    volatile RwV3d dir;'))

    def test_real_asm_and_plain_c_are_not(self):
        for text in ['    __asm__ __volatile__("vmul.xyz %0, %1, %2" : "=j"(a) : "j"(b), "j"(c));',
                     '    __asm__ __volatile__("sq $0, %0" : "=m"(x));', '    register int i;',
                     '    *(volatile unsigned int *)0x10000000 = 0;', 'volatile int frame_count;']:
            self.assertFalse(status.FORCED.search(text), text)
            self.assertFalse(status.VOLATILE_LOCAL.search(text), text)

    def test_a_volatile_ruled_the_originals_own_is_no_trick_but_a_pin_beside_it_is(self):
        ruled = "int f(void) { return *(volatile int *)&x; }\nvoid g(void)\n{\n    volatile int a;\n}\n"
        with tempfile.TemporaryDirectory() as folder:
            for name, code, trick in [("sound_out_of_range", ruled, False), ("another_function", ruled, True),
                                      ("sound_out_of_range", ruled + '    register int x asm("$5");\n', True)]:
                path = os.path.join(folder, name + ".c")
                with open(path, "w") as f:
                    f.write(code)
                self.assertEqual(status.forced(path), trick, name)

    def test_the_ruled_files_are_there(self):
        for name in status.RULED_ORIGINAL:
            with open(os.path.join(status.ROOT, "src", name + ".c")) as f:
                self.assertIn("volatile", f.read(), name)


class Markdown(unittest.TestCase):
    TABLE = [row("a", "match", 300), row("h", "match-forced"), row("b", "replays-all"), row("c", "replays-part", words=3, ran=6, cited="yes"),
             row("d", "replays-part", words=90, ran=2), row("e", "unchecked", words=5),
             row("f", "missing", 400, part="engine"), row("g", "inside")]

    def test_counts_and_shares(self):
        text = status.markdown(self.TABLE)
        self.assertIn("| Matches the original byte for byte, in plain C | 1 | 12% | 300 | 23% |", text)
        self.assertIn("| Matches byte for byte only with a compiler trick (`forced()` in `status.py`) | 1 | 12% | 100 | 8% |", text)
        self.assertIn("| **Proven on every path (the three above)** | **3** | **38%** | **500** | **38%** |", text)
        self.assertIn("| **All the game's functions** | **8** | **100%** | **1300** | **100%** |", text)
        self.assertIn("In the 2 functions the replays run only in part, 12 of 20 instructions never run (60%)", text)
        self.assertIn("| engine | 1 | 0 (0%) | 0 | 0 | 1 |", text)
        self.assertIn("| gameplay | 7 | 3 (43%) | 2 | 1 | 0 |", text)

    def test_work_lists(self):
        text = status.markdown(self.TABLE)
        self.assertIn("## Not written: 1", text)
        self.assertIn("| `f` | 0x100000 | 400 | 10 of 10 |  |", text)
        self.assertIn("## Unchecked: 1", text)
        self.assertIn("| `e` | 5 | 100 |  |", text)
        self.assertIn("within 20 words of a match: 1", text)
        self.assertIn("| `c` | 3 | 4 of 10 | yes |", text)
        self.assertIn("not near a match: 1", text)
        self.assertIn("| `d` | 8 of 10 | 1 of 2 |  |", text)

    def test_the_same_tree_gives_the_same_text(self):
        self.assertEqual(status.markdown(self.TABLE), status.markdown(list(reversed(self.TABLE))))


if __name__ == "__main__":
    unittest.main()
