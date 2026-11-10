"""Tests of status.py: a function's state from what match_check.py and the coverage map say, and the table.

    python3 -m unittest scripts/tests/test_status.py

No game files and no toolchain: the states and the Markdown are made from rows written here.
"""
import os
import sys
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


class Markdown(unittest.TestCase):
    TABLE = [row("a", "match", 300), row("b", "replays-all"), row("c", "replays-part", words=3, ran=6, cited="yes"),
             row("d", "replays-part", words=90, ran=2), row("e", "unchecked", words=5),
             row("f", "missing", 400, part="engine"), row("g", "inside")]

    def test_counts_and_shares(self):
        text = status.markdown(self.TABLE)
        self.assertIn("| Matches the original byte for byte | 1 | 14% | 300 | 25% |", text)
        self.assertIn("| **Proven on every path (the two above)** | **2** | **29%** | **400** | **33%** |", text)
        self.assertIn("| **All the game's functions** | **7** | **100%** | **1200** | **100%** |", text)
        self.assertIn("In the 2 functions the replays run only in part, 12 of 20 instructions never run (60%)", text)
        self.assertIn("| engine | 1 | 0 (0%) | 0 | 0 | 1 |", text)
        self.assertIn("| gameplay | 6 | 2 (33%) | 2 | 1 | 0 |", text)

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
