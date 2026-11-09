"""Tests of match_check.py: the byte-for-byte checker.

    RLH_DATA=... python3 -m unittest scripts/tests/test_match_check.py

A file that matches is a MATCH; a wrong OWN address is a WRONG ADDRESS though every word matches; a changed
instruction is NO MATCH; and the tolerated assembler nop is dropped only where the game's assembler has none.
Needs the toolchain (`compilers/`).
"""
import os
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
                f.write("OWN(0x40fd04) int toggle;\n")
            with self.assertRaises(SystemExit):
                sc.header_addresses(d)

    def test_own_addresses(self):
        self.assertEqual(sc.own_addresses(SCREEN05), {"screen05_toggle": 0x40fd04})


class Verdicts(unittest.TestCase):
    def test_match(self):
        ok, lines = mc.check((SCREEN05, False, False))
        self.assertTrue(ok, lines)
        self.assertIn("MATCH (5 words, 2 addresses right", lines[0])

    def test_wrong_own_address(self):
        with tempfile.TemporaryDirectory() as work:
            ok, lines = mc.check((variant("OWN(0x40fd04)", "OWN(0x40fd08)", work), False, False))
        self.assertFalse(ok)
        self.assertIn("WRONG ADDRESS", lines[0])
        self.assertIn("ours 0x40fd08, original 0x40fd04", "\n".join(lines))

    def test_changed_instruction(self):
        with tempfile.TemporaryDirectory() as work:
            ok, lines = mc.check((variant("screen05_toggle ^ 1", "screen05_toggle ^ 2", work), False, False))
        self.assertFalse(ok)
        self.assertIn("NO MATCH", lines[0])

    def test_a_name_twice(self):
        with tempfile.TemporaryDirectory() as work:
            ok, lines = mc.check((variant("OWN(0x40fd04)", "OWN(0x2ef960)", work), False, False))
        self.assertFalse(ok)
        self.assertIn("already named menu_load_state", lines[0])


def mtc1(rt, fs): return 0x11 << 26 | 4 << 21 | rt << 16 | fs << 11
def swc1(ft, off, base=6): return 0x39 << 26 | base << 21 | ft << 16 | off
def beq(rs, rt, off): return 4 << 26 | rs << 21 | rt << 16 | (off & 0xFFFF)


class AssemblerNops(unittest.TestCase):
    def test_partner_only(self):
        ws = [mtc1(1, 1), 0, swc1(0, 8), mtc1(1, 1), 0, swc1(1, 8)]
        self.assertEqual(mc.partner_nops(ws), [1])         # $f1 then $f0: dropped; $f1 then $f1: kept

    def test_branch_reaimed(self):
        ws = [beq(4, 0, 4), 0, mtc1(1, 1), 0, swc1(0, 8), 0x03E00008]
        out, new = mc.drop(ws, {3})
        self.assertEqual(out[0] & 0xFFFF, 3)                # to the jr ra, one word nearer
        self.assertEqual(len(out), 5)


if __name__ == "__main__":
    unittest.main()
