"""Tests of verdict.py's --adopt: the MATCH verdict written into a file that has none.

    python3 -m unittest scripts/tests/test_verdict.py

Only the text is tested here (no game files, no toolchain): where the verdict goes, how the comment's own text
follows it, and that verdict.py and gate.py then read the file as a matching one.
"""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))

import verdict  # noqa: E402

DAY = "2026-11-10"
VERDICT = f"byte for byte the original's (match_check.py: MATCH, {DAY}, adopted)."


class Adopted(unittest.TestCase):
    def test_one_line_comment(self):
        text = "/* vec3_zero 0x1d0000: sets the three components to 0. */\n#include \"maths.h\"\n"
        self.assertEqual(verdict.adopted(text, DAY),
                         f"/* vec3_zero 0x1d0000: {VERDICT} Sets the three components to 0. */\n"
                         "#include \"maths.h\"\n")

    def test_comment_over_several_lines(self):
        text = "/* door_open 0x1c0000: opens the door\n * unless it is locked. */\nint x;\n"
        self.assertEqual(verdict.adopted(text, DAY),
                         f"/* door_open 0x1c0000: {VERDICT}\n * Opens the door\n * unless it is locked. */\nint x;\n")

    def test_a_name_keeps_its_case(self):
        for start in ("anim_update's caller", "v0 is the count", "memcpy(dst) of the block", "The door",
                      "v dotted with the rows"):
            text = f"/* f 0x100000: {start}. */\n"
            self.assertIn(f"adopted). {start}.", verdict.adopted(text, DAY))

    def test_a_is_a_word(self):
        self.assertIn("adopted). A random angle. */", verdict.adopted("/* f 0x100000: a random angle. */", DAY))

    def test_reads_back_as_a_match(self):
        new = verdict.adopted("/* f 0x100000: returns 1. */\nint f(void) { return 1; }\n", DAY)
        start, end, kind, reason, count = verdict.find(new)
        self.assertEqual((kind, reason, count), ("MATCH", "", None))
        self.assertIsNotNone(end)                                   # its parenthesis closes
        self.assertIn("match_check.py: MATCH", new.splitlines()[0])  # what gate.py's first_line_claim reads

    def test_no_start_no_verdict(self):
        self.assertIsNone(verdict.adopted("#include \"maths.h\"\n", DAY))
        self.assertIsNone(verdict.adopted("/* Two functions of the pool. */\n", DAY))

    def test_a_file_with_a_verdict_has_one(self):
        for text in ("/* f 0x100000: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Does. */\n",
                     "/* f 0x100000: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 9 words, "
                     "original 9; register choice). Does. */\n"):
            self.assertIsNotNone(verdict.find(text))


class EachFunction(unittest.TestCase):
    def test_a_file_matches_when_all_its_functions_do(self):
        lines = ["src/a.c: a: MATCH (10 words, 2 addresses right)",
                 "src/b.c: b: MATCH (3 words, 0 addresses right)",
                 "src/b.c: b_tail: NO MATCH (4 word(s) differ, ours 9 words, original 9, first at +0x4)",
                 "src/c.c: c: WRONG ADDRESS (the words match; 1 of 1 addresses wrong)",
                 "353 of 1395 files match"]
        self.assertEqual(verdict.each_function(lines),
                         {"src/a.c": ["MATCH"], "src/b.c": ["MATCH", "NO MATCH"], "src/c.c": ["WRONG ADDRESS"]})
        # results() keeps a file's last line, as before
        self.assertEqual(verdict.results([], lines)["src/b.c"], ("NO MATCH", 4, 9, 9))


if __name__ == "__main__":
    unittest.main()
