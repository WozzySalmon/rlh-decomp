"""Tests of build_game.py: the whole game from src/.

    RLH_DATA=... python3 scripts/tests/test_build_game.py

The game built is the disc's file. A wrong number, a function that outgrew its place, a missing file and a string with no
known place are each found, not filled in from the disc.
Needs the toolchain (`compilers/`).
"""
import contextlib
import glob
import io
import multiprocessing
import os
import re
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPTS = os.path.dirname(HERE)
ROOT = os.path.dirname(SCRIPTS)
sys.path.insert(0, SCRIPTS)
if not (os.environ.get("RLH_ELF") or os.environ.get("RLH_DATA")):
    raise unittest.SkipTest("set RLH_DATA (or RLH_ELF) to run the game builder's tests")

import build_game as bg  # noqa: E402
import match_check as mc  # noqa: E402

SRC = "src/loading_image.c"                  # strings, a jump table and calls to nothing


def linked(change=lambda text: text, layout=None):
    """link_one of loading_image.c with its text changed, built in a folder of its own."""
    out = bg.OUT
    with tempfile.TemporaryDirectory() as d:
        os.makedirs(os.path.join(d, "obj"))
        p = os.path.join(d, "loading_image.c")
        with open(SRC) as f:
            text = f.read()
        with open(p, "w") as f:
            f.write(change(text))
        try:
            bg.OUT = d
            error, _ = bg.compile_one(p)
            assert not error, error
            return bg.link_one((p, bg.read_layout()[SRC] if layout is None else layout, False))
        finally:
            bg.OUT = out


def is_the_games(code, data):
    return all(mc.ORIG.read(a, len(b)) == b for a, b in [(a, b) for a, b, _ in code] + data)


class OneFile(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        os.chdir(ROOT)
        mc.setup()

    def test_it_links_to_the_games_bytes(self):
        _, code, data, _, unchecked, error = linked()
        self.assertIsNone(error)
        self.assertFalse(unchecked)
        self.assertEqual(len(data), 9)       # eight names and the jump table
        self.assertTrue(is_the_games(code, data))

    def test_a_wrong_case_number_shows(self):
        _, code, data, _, _, error = linked(lambda t: t.replace("case 25:", "case 26:"))
        self.assertIsNone(error)
        self.assertFalse(is_the_games(code, data))

    def test_a_function_too_long_for_its_place(self):
        more = "    if (game_state == 99) loading_image_name = loading_default_images[game_state];\n    return loading"
        error = linked(lambda t: t.replace("    return loading", more))[5]
        self.assertIn("too long for its place", error)

    def test_a_string_with_no_known_place(self):
        self.assertIn("--layout", linked(layout={})[5])


class Images(unittest.TestCase):
    def test_two_files_may_share_bytes_but_not_disagree(self):
        img = bg.Image(mc.sc.slurp(mc.sc.ELF, True))
        img.put(0x3FA500, b"AB\0", "a.c")
        img.put(0x3FA501, b"B\0", "b.c")
        with self.assertRaisesRegex(bg.LinkError, "a.c"):
            img.put(0x3FA500, b"X", "b.c")
        with self.assertRaisesRegex(bg.LinkError, "outside"):
            img.put(0x411500, b"X", "a.c")   # .bss is not in the file


class WholeGame(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        os.chdir(ROOT)
        cls.said = io.StringIO()
        argv, sys.argv = sys.argv, ["build_game.py"]
        try:
            with contextlib.redirect_stdout(cls.said):
                cls.exit = bg.main()
        finally:
            sys.argv = argv
        layout = bg.read_layout()
        with multiprocessing.Pool() as pool:
            cls.results = pool.map(bg.link_one, [(s, layout.get(s, {}), False) for s in sorted(glob.glob("src/*.c"))],
                                   chunksize=8)
        cls.original = mc.sc.slurp(mc.sc.ELF, True)

    def test_it_is_the_discs_file(self):
        self.assertEqual(self.exit, 0, self.said.getvalue())
        self.assertIn("the same file", self.said.getvalue())

    def test_what_comes_from_the_disc_is_what_says_unchecked(self):
        with open("research/status.md") as f:
            unchecked = int(re.search(r"Written, no check holds[^|]*\| (\d+)", f.read()).group(1))
        self.assertEqual(sum(r[4] for r in self.results), unchecked)

    def test_a_missing_file_is_not_filled_in_from_the_disc(self):
        with self.assertRaisesRegex(bg.LinkError, "loading_image"):
            bg.build(False, [r for r in self.results if r[0] != SRC], self.original)

    def test_a_routine_the_export_does_not_name_is_missed_too(self):
        """Half of a function gone: its first word is there, so only what reaches the rest can tell."""
        cut = [(s, [(a, w[:len(w) // 8 * 4], n) for a, w, n in c] if s == SRC else c, *rest) for s, c, *rest in self.results]
        with self.assertRaisesRegex(bg.LinkError, "reaches words no file"):
            bg.build(False, cut, self.original)


if __name__ == "__main__":
    unittest.main()
