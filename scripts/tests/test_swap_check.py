"""Tests of swap_check.py: the checker itself.

    RLH_DATA=... python3 -m unittest discover -s scripts/tests

The proofs the handoff asks for (2026-11-06), on synthetic cases from the
executable's boot RAM: a correct function is SAME, one with a deliberate
mistake DIFFERS at a named address, and one the replay never runs is
UNREACHED. `RealPlay` repeats the first two from a savestate; it is skipped
when the savestates aren't there. Needs the toolchain (`compilers/`).
"""
import os
import re
import struct
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPTS = os.path.dirname(HERE)
ROOT = os.path.dirname(SCRIPTS)
sys.path.insert(0, SCRIPTS)
if not (os.environ.get("RLH_ELF") or os.environ.get("RLH_DATA")):
    raise unittest.SkipTest("set RLH_DATA (or RLH_ELF) to run the swap checker's tests")

import elf_fix  # noqa: E402
import swap_check as sc  # noqa: E402

MATRIX = os.path.join(HERE, "fixtures", "matrix_identity.c")   # its loop form, before the matching rewrite (2026-11-16)
CLIP = os.path.join(HERE, "fixtures", "anim_clip_length.c")
MATRIX_AT, CLIP_AT = 0x1B7888, 0x19DEB8
SIN_TABLE = 0x35E740           # include/maths.h
SCRATCH = 0x01000000           # zeros in the boot RAM
QUIET = dict(say=lambda *_: None)


def mutated(path, old, new, work):
    """A copy of `path` with one change."""
    with open(path) as f:
        text = f.read()
    if old not in text:
        raise AssertionError(f"{old!r} not in {path}")
    out = os.path.join(work, os.path.basename(path))
    with open(out, "w") as f:
        f.write(text.replace(old, new, 1))
    return out


class Headers(unittest.TestCase):
    def addresses(self, text):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, "a.h"), "w") as f:
                f.write(text)
            return sc.header_addresses(d)

    def test_forms(self):
        found = self.addresses(
            "#define AT(address)\n"
            "extern int count AT(0x10);\n"
            "extern float table[2048] AT(0x20);   /* a note */\n"
            "extern struct Thing *things AT(0x30);\n"
            "extern void (*hook)(int, int) AT(0x40);\n"
            "extern char grid[4][8] AT(0x50);\n"
            "double convert(float x) AT(0x70);\n"
            "/* extern int commented AT(0x60); */\n")
        self.assertEqual(found, {"count": 0x10, "table": 0x20, "things": 0x30, "hook": 0x40, "grid": 0x50,
                                 "convert": 0x70})

    def test_twice_is_refused(self):
        with self.assertRaises(SystemExit):
            self.addresses("extern int a AT(0x10);\nextern int a AT(0x14);\n")

    def test_repository_headers(self):
        found = sc.header_addresses()
        self.assertEqual(found["sin_table"], SIN_TABLE)


class Branches(unittest.TestCase):
    def test_conditional(self):
        def i(op, rs, rt, low=0): return op << 26 | rs << 21 | rt << 16 | low
        self.assertTrue(sc.conditional(i(4, 4, 5)))        # beq a0,a1
        self.assertFalse(sc.conditional(i(4, 0, 0)))       # b (beq zero,zero)
        self.assertTrue(sc.conditional(i(21, 2, 0)))       # bnel v0,zero
        self.assertTrue(sc.conditional(i(1, 4, 0)))        # bltz a0
        self.assertFalse(sc.conditional(i(1, 0, 17)))      # bal (bgezal zero)
        self.assertTrue(sc.conditional(i(7, 4, 0)))        # bgtz a0
        self.assertTrue(sc.conditional(i(17, 8, 1)))       # bc1t
        self.assertFalse(sc.conditional(i(17, 0, 0)))      # mfc1
        self.assertFalse(sc.conditional(2 << 26))          # j
        self.assertFalse(sc.conditional(sc.JR_RA))


class Building(unittest.TestCase):
    def test_elf_fix(self):
        with tempfile.TemporaryDirectory() as d:
            obj = os.path.join(d, "m.o")
            subprocess.run([os.path.join(SCRIPTS, "build.sh"), MATRIX, obj], check=True)
            out = os.path.join(d, "r.o")
            r = subprocess.run(["mips-linux-gnu-ld", "-EL", "-r", "-o", out, obj], capture_output=True, text=True)
            self.assertIn("local symbol", r.stderr, "the old assembler's object should need the fix")
            self.assertTrue(elf_fix.fix(obj))
            self.assertFalse(elf_fix.fix(obj))
            subprocess.run(["mips-linux-gnu-ld", "-EL", "-r", "-o", out, obj], check=True)

    def test_link(self):
        with tempfile.TemporaryDirectory() as d:
            table, code, files = sc.link(MATRIX, sc.Symbols(), d)
        self.assertEqual(table, {"matrix_identity": (sc.CODE_AT, MATRIX_AT)})
        self.assertEqual(code[0][0], sc.CODE_AT)
        self.assertEqual(files, {MATRIX: ["matrix_identity"]})

    def test_ghidra_names_refused(self):
        with tempfile.TemporaryDirectory() as d:
            src = mutated(MATRIX, "int i, j;", "int i, j; extern int DAT_00410978;", d)
            with self.assertRaises(SystemExit) as e:
                sc.link(src, sc.Symbols(), d)
            self.assertIn("FUN_/DAT_", str(e.exception))

    def test_unknown_name_refused(self):
        with tempfile.TemporaryDirectory() as d:
            src = mutated(MATRIX, "row[i][j] = ", "row[i][j] = (float)no_such_global + ", d)
            src = mutated(src, "int i, j;", "int i, j; extern int no_such_global;", d)
            with self.assertRaises(SystemExit) as e:
                sc.link(src, sc.Symbols(), d)
            self.assertIn("no_such_global", str(e.exception))


class ReturnAddresses(unittest.TestCase):
    """A word holding a return address into a swapped function counts the
    same as the new code's return address after a call to the same
    function, and as nothing else."""
    class Memory:
        def __init__(self, words):
            self.words = words

        def r32(self, a):
            return self.words.get(a, 0)

    JAL = staticmethod(lambda target: 0x0C000000 | (target >> 2))

    def alike(self, orig_words, swap_words, idx):
        found = set()
        left = sc.return_addresses_alike(self.Memory(orig_words), self.Memory(swap_words),
                                         sc.np.array(idx), [(0x149000, 0x14A000)],
                                         {0x2000100: 0x149000}, found)
        return left.tolist(), found

    def test_same_callee(self):
        data = 0x868E38
        orig = {data: 0x149CB0, 0x149CA8: self.JAL(0x147D60)}
        swap = {data: 0x2000140, 0x2000138: self.JAL(0x147D60)}
        left, found = self.alike(orig, swap, [data, data + 1])
        self.assertEqual((left, found), ([], {data}))

    def test_other_callee_differs(self):
        data = 0x868E38
        orig = {data: 0x149CB0, 0x149CA8: self.JAL(0x147D60)}
        swap = {data: 0x2000140, 0x2000138: self.JAL(0x147D68)}
        self.assertEqual(self.alike(orig, swap, [data]), ([data], set()))

    def test_stack_addresses_alike(self):
        data = 0x51E704
        lo, _ = sc.STACK_WINDOW
        left, found = self.alike({data: lo + 0xFFBE0}, {data: lo + 0xFFB40}, [data])
        self.assertEqual((left, found), ([], {data}))

    def test_stack_address_against_other_differs(self):
        data = 0x51E704
        lo, _ = sc.STACK_WINDOW
        self.assertEqual(self.alike({data: lo + 0xFFBE0}, {data: 0x51E000}, [data]), ([data], set()))

    def test_not_after_a_call_differs(self):
        data = 0x868E38
        orig = {data: 0x149CB0}
        swap = {data: 0x2000140}
        self.assertEqual(self.alike(orig, swap, [data]), ([data], set()))


class NativeScrub(unittest.TestCase):
    """The stack scrub inside the machine leaves the RAM as the Python one
    did: a caller F calls G, both checked; junk below sp before the call
    and G's frame after it are cleared alike."""
    F, G = sc.CODE_AT, sc.CODE_AT + 0x40

    def ran(self, python):
        e = sc.r5900.R5900(sc.ELF)
        jal = 0x0C000000 | (self.G >> 2) & 0x03FFFFFF
        f = [0x27BDFFF0, 0xAFBF0000, jal, 0, 0x8FBF0000, 0x03E00008, 0x27BD0010]   # addiu sp,-16; sw ra; jal G; nop; lw ra; jr ra; addiu sp,16
        g = [0x27BDFFE0, 0xAFA90000, 0xAFA9001C, 0x03E00008, 0x27BD0020]            # addiu sp,-32; sw t1,0(sp); sw t1,28(sp); jr ra; addiu sp,32
        for base, words in ((self.F, f), (self.G, g)):
            for k, w in enumerate(words):
                e.w32(base + 4 * k, w)
        top = sc.r5900.STACK_TOP
        e.mem[top - 0x400:top] = b"\xaa" * 0x400
        if python:
            e.py_scrub = sc.StackScrub(e, [self.F, self.G])
        else:
            e.scrub([self.F, self.G], [], sc.DEAD_STACK, sc.STACK_WINDOW)
        e.call(self.F, regs={"t1": 0x11223344})
        return bytes(e.mem), e

    def test_same_as_python(self):
        py, p = self.ran(True)
        native, e = self.ran(False)
        top = sc.r5900.STACK_TOP
        self.assertEqual(py, native)
        self.assertNotIn(b"\xaa", native[top - 0x400:top])   # F's own saved ra stays: the run ends on its return
        self.assertEqual(e.scrub_pending(), sum(map(len, p.py_scrub.pending.values())))   # F's call: 1


class Hardware(unittest.TestCase):
    """The draw pass's machine: the EE's registers as memory, a started DMA
    finished at once, and a handler run between two instructions."""
    F, H = sc.CODE_AT, sc.CODE_AT + 0x80

    def machine(self, words, at=None):
        ram, sc.r5900.RAM = sc.r5900.RAM, 0x02220000
        try:
            e = sc.r5900.R5900(sc.ELF)
        finally:
            sc.r5900.RAM = ram
        for k, w in enumerate(words):
            e.w32((at or self.F) + 4 * k, w)
        return e

    def test_dma_done_at_once(self):
        e = self.machine([
            0x3C081000, 0x35089000,   # t0 = VIF1 CHCR
            0x24090105, 0xAD090000,   # CHCR = chain mode, STR
            0x8D0A0000,               # t2 = CHCR
            0x3C0B1000, 0x356BE010,   # t3 = D_STAT
            0x8D6C0000,               # t4 = D_STAT
            0x240D0002, 0xAD6D0000,   # D_STAT = 2: clears CIS1
            0x8D6E0000,               # t6 = D_STAT
            0x3C0F0002, 0xAD6F0000,   # D_STAT = 1 << 17: flips CIM1
            0x8D700000,               # s0 = D_STAT
            0x03E00008, 0])
        e.call(self.F)
        self.assertEqual(e.r[10] & 0xFFFFFFFF, 0xF0000005)   # STR clear, an end tag with IRQ
        self.assertEqual(e.r[12], 2)
        self.assertEqual(e.r[14], 0)
        self.assertEqual(e.r[16], 0x20000)

    def test_interrupt_keeps_the_registers(self):
        e = self.machine([0x24090005, 0, 0x01241021, 0x03E00008, 0])   # t1 = 5; nop; v0 = t1 + a0
        for k, w in enumerate([0x24820001, 0xAF820000, 0x24090063, 0x24040000, 0x03E00008, 0]):
            e.w32(self.H + 4 * k, w)                                      # *gp = a0 + 1; t1 = 99; a0 = 0
        e.watch[self.F + 4] = lambda m: m.interrupt(self.H, 3, sc.INT_STACK)
        e.call(self.F, regs={"a0": 3})
        self.assertEqual(e.r[2], 8)
        self.assertEqual(e.r32(sc.GP), 4)

    def test_draw_that_stops_is_undone(self):
        e = self.machine([0x3C091234, 0xAF890000, 0x7000003F])   # t1 = 0x12340000; *gp = t1; an MMI the interpreter lacks
        e.w32(sc.GP, 7)
        e.r[2] = 5
        draw_at, sc.FRAME_DRAW = sc.FRAME_DRAW, self.F
        try:
            sc.draw(e)
        finally:
            sc.FRAME_DRAW = draw_at
        self.assertEqual(e.r32(sc.GP), 7)
        self.assertEqual(e.r[2], 5)
        self.assertIn("MMI", e.draw_stop)


@unittest.skipUnless(sc.replay_trace.disc.iso_path(), "no disc image (RLH_ISO)")
class Disc(unittest.TestCase):
    """The disc image as the PS2 reads it: a file found by the game's path
    holds the extracted file's bytes from its first sector."""
    def test_file_is_the_extracted_one(self):
        with sc.replay_trace.disc.Disc(sc.replay_trace.disc.iso_path()) as d:
            r = d.find("\\SYSTEM.CNF;1")
            with open(os.path.join(os.path.dirname(sc.ELF), "SYSTEM.CNF"), "rb") as f:
                want = f.read()
            self.assertEqual(r["size"], len(want))
            self.assertEqual(d.sectors(r["lsn"], 1)[:len(want)], want)
            self.assertIsNone(d.find("\\LVL\\NO_SUCH.PSX;1"))


class Names(unittest.TestCase):
    def test_state_names(self):
        self.assertEqual(sc.state_name("c1d02a-35-robot-lure"), "c1d02a-35-robot-lure")
        self.assertEqual(sc.state_name("/x/savestates/c1d02a-35-robot-lure.p2s"), "c1d02a-35-robot-lure")
        self.assertEqual(sc.state_name("run/u0000001-C1D01a"), "run/u0000001-C1D01a")
        self.assertEqual(sc.state_name("/x/playthrough traces/run.states/u0000001-C1D01a.p2s"), "run/u0000001-C1D01a")
        self.assertEqual(sc.state_path("run/u1-L"), os.path.join(sc.RUNS, "run.states", "u1-L.p2s"))
        self.assertEqual(sc.state_case("run/u1-L")["run"], "run")
        self.assertIsNone(sc.state_case("c1d02a-35-robot-lure")["run"])


PATCHED = os.path.join(sc.STATES, "c2d03a-37-chapter-2.p2s")   # made with PCSX2's widescreen patch on


@unittest.skipUnless(os.path.exists(PATCHED), "no savestate made with the widescreen patch")
class EmulatorPatches(unittest.TestCase):
    def test_widescreen_undone_gamedb_kept(self):
        raw = sc.ps2_reference.read_entry(PATCHED, "eeMemory.bin")
        ram = sc.replay_trace.state_ram(PATCHED)
        disc = sc.r5900.R5900(sc.ELF, boot=False).mem
        word = lambda m, a: struct.unpack_from("<I", m, a)[0]  # noqa: E731
        self.assertEqual(word(raw, 0x19FE60), 0x461E0583)      # the patch's div.s $f22, $f0, $f30
        for a in (0x110838, 0x110840, 0x16F328, 0x16F330, 0x19FE60):
            self.assertEqual(word(ram, a), word(disc, a))
        self.assertEqual(word(ram, 0x19FE60), 0x46000586)      # mov.s $f22, $f0
        for a in sc.replay_trace.GAMEDB_PATCHED:
            self.assertEqual(word(ram, a), word(raw, a))
            self.assertNotEqual(word(ram, a), word(disc, a))
        self.assertEqual(ram[0x200000:], raw[0x200000:])       # data untouched


class HeldOut(unittest.TestCase):
    def test_refused_by_name(self):
        held = sorted(sc.expected.load()["holdout"])
        self.assertTrue(held)
        with self.assertRaises(SystemExit) as e:
            sc.check_states([held[0]])
        self.assertIn("held-out", str(e.exception))
        with self.assertRaises(SystemExit):
            sc.check(MATRIX, states=[held[0] + ".p2s"], **QUIET)
        self.assertFalse(set(held) & set(sc.usable_states()))


class Synthetic(unittest.TestCase):
    """The three proofs on the boot RAM: matrix_identity called directly on
    the sine table, and a call that never reaches it."""
    CASE = [{"name": "identity on sin_table", "entry": MATRIX_AT, "regs": {"a0": SIN_TABLE}, "v0": False}]

    def test_correct_is_same(self):
        r = sc.check(MATRIX, updates=2, cases=self.CASE, **QUIET)
        self.assertEqual(r["verdict"], "SAME")
        c = r["functions"]["matrix_identity"]
        self.assertTrue(c["reached"])
        self.assertEqual((c["ran"], c["instructions"], c["never"]), (20, 20, []))
        self.assertEqual(c["tail"], [0x50, 0x54])

    def test_mistake_differs_at_named_address(self):
        with tempfile.TemporaryDirectory() as d:
            src = mutated(MATRIX, "i == j ?", "i == j && i != 3 ?", d)
            r = sc.check(src, updates=2, cases=self.CASE, **QUIET)
        self.assertEqual(r["verdict"], "DIFFERS")
        detail = "\n".join(r["states"][0]["detail"])
        self.assertIn("update 0 differs", detail)
        self.assertRegex(detail, r"0x35e77c sin_table\+0x3c \(4 bytes\): original 00 00 80 3f, swapped 00 00 00 00")

    def test_unreached_is_not_a_pass(self):
        case = [{"name": "clip length of nothing", "entry": CLIP_AT, "regs": {"a0": SCRATCH}, "v0": False}]
        r = sc.check(MATRIX, updates=2, cases=case, **QUIET)
        self.assertEqual(r["verdict"], "UNREACHED")
        self.assertFalse(r["functions"]["matrix_identity"]["reached"])

    def test_one_way_branches(self):
        case = [{"name": "clip length of nothing", "entry": CLIP_AT, "regs": {"a0": SCRATCH}}]
        r = sc.check(CLIP, updates=1, cases=case, **QUIET)
        self.assertEqual(r["verdict"], "SAME")
        c = r["functions"]["anim_clip_length"]
        self.assertEqual(c["one_way"], [(0x8, "only taken")])
        self.assertEqual(c["never"], [0x10, 0x14, 0x18])   # +0xc: beq's delay slot


class Batch(unittest.TestCase):
    """Two files checked as one: matrix_identity and anim_clip_length, each
    reached by its own case. With a mistake in one, the split finds it
    and the other file stays SAME."""
    CASES = Synthetic.CASE + [{"name": "clip length of nothing", "entry": CLIP_AT, "regs": {"a0": SCRATCH}}]

    def test_both_same(self):
        r = sc.check([MATRIX, CLIP], updates=2, cases=self.CASES, **QUIET)
        self.assertEqual(r["verdict"], "SAME")
        self.assertEqual(r["files"], {MATRIX: "SAME", CLIP: "SAME"})
        self.assertEqual(r["culprits"], [])

    def test_mistake_blamed_on_its_file(self):
        for first in (True, False):
            with tempfile.TemporaryDirectory() as d:
                bad = mutated(MATRIX, "i == j ?", "i == j && i != 3 ?", d)
                srcs = [bad, CLIP] if first else [CLIP, bad]
                r = sc.check(srcs, updates=2, cases=self.CASES, **QUIET)
            self.assertEqual(r["verdict"], "DIFFERS")
            self.assertEqual(r["culprits"], [[bad]])
            self.assertEqual(r["files"], {bad: "DIFFERS", CLIP: "SAME"})

    def test_calls_between_files_go_to_the_original(self):
        """A file of the batch calling (or taking the address of) a function
        another file defines gets the original's address, as alone: a
        stored function pointer stays the game's."""
        with tempfile.TemporaryDirectory() as d:
            src = mutated(CLIP, "return play->clip->length;",
                          "matrix_identity((void *)0); return play->clip->length;", d)
            src = mutated(src, "float anim_clip_length(", "void matrix_identity(void *m);\nfloat anim_clip_length(", d)
            table, code, _ = sc.link([MATRIX, src], sc.Symbols(), d)
        words = [struct.unpack_from("<I", data, k)[0] for _, data in code for k in range(0, len(data) - 3, 4)]
        self.assertIn(0x0C000000 | MATRIX_AT >> 2, words)
        self.assertNotIn(0x0C000000 | table["matrix_identity"][0] >> 2 & 0x03FFFFFF, words)

    def test_same_function_twice_refused(self):
        with tempfile.TemporaryDirectory() as d:
            copy = mutated(MATRIX, "int i, j;", "int i, j; ", d)
            with self.assertRaises(SystemExit) as e:
                sc.link([MATRIX, copy], sc.Symbols(), d)
            self.assertIn("another file of the batch", str(e.exception))


STATE = "c1d02a-35-robot-lure"


@unittest.skipUnless(os.path.exists(os.path.join(sc.STATES, STATE + ".p2s")), "no savestates")
class RealPlay(unittest.TestCase):
    """anim_clip_length, reached by the level update from the robot-lure
    state, swapped in for 30 updates."""
    def test_correct_is_same(self):
        r = sc.check(CLIP, states=[STATE], updates=30, **QUIET)
        self.assertEqual(r["verdict"], "SAME")
        self.assertEqual(r["states"][0]["updates"], 30)

    def test_mistake_differs(self):
        with tempfile.TemporaryDirectory() as d:
            src = mutated(CLIP, "return play->clip->length;", "return play->clip->length * 0.5f;", d)
            r = sc.check(src, states=[STATE], updates=30, **QUIET)
        self.assertEqual(r["verdict"], "DIFFERS")
        self.assertTrue(re.search(r"update \d+ differs", "\n".join(r["states"][0]["detail"])))


RUN, RECEIPT = "playthrough-20261106-093447", "u0043326-C1D02a"


@unittest.skipUnless(os.path.exists(sc.state_path(f"{RUN}/{RECEIPT}")), "no playthrough")
class Playthrough(unittest.TestCase):
    """The owner's first recorded playthrough: a snapshot replayed with the
    player's input. Five updates in, the player picks something up (Cross):
    the receipt opens, and the PS2's next row is back in play, so the
    replay closes it there and the world goes on."""
    def test_receipt_closed_where_the_ps2_closed_it(self):
        case = sc.state_case(f"{RUN}/{RECEIPT}")
        e = sc.machine(*sc.case_start(case))
        pressed = sc.case_input(e, case)
        self.assertTrue(pressed)
        closed = []
        for n in range(8):
            self.assertIsNone(sc.update(e, case, pressed))
            if e.r32(sc.MODE) == 2:
                self.assertEqual(e.mem[0x40FC7C], 2, "the receipt (screen 0xe) on the stack")
            if pressed.follow(e):
                closed.append(n)
        self.assertEqual(closed, [4])
        self.assertEqual(e.r32(sc.MODE), 0)


if __name__ == "__main__":
    unittest.main()
