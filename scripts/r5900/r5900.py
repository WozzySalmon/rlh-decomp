"""Small R5900 (PS2 Emotion Engine) interpreter for differential testing.

Runs single game functions from the executable with chosen registers and
memory, to compare their results with the Rust port. Covers the integer ISA
(with branch delay slots), the EE FPU (single precision, ACC ops), VU0 macro
mode (COP2), 128-bit LQ/SQ and a few MMI moves. Calls to addresses listed in
`stubs` return at once with chosen results. Not a full emulator: no
exceptions, caches, DMA or timing.

The machine is the Rust library in `native/` (built on first use, with
cargo, into the repository's `target/r5900/`), reached through ctypes;
this module keeps the registers in Python lists and the RAM in a
bytearray, and copies the registers in and out around each run. The float
helpers below state the same rules for the scripts that build inputs.
"""
import ctypes
import glob
import math
import os
import struct
import subprocess

RETURN = 0x0FF00000
STACK_TOP = 0x01F00000
HEAP = 0x01800000
RAM = 0x02000000
M64 = (1 << 64) - 1


def f2u(x):
    try:
        return struct.unpack("<I", struct.pack("<f", x))[0]
    except OverflowError:
        return 0x7F7FFFFF if x > 0 else 0xFF7FFFFF


def u2f(u):
    return struct.unpack("<f", struct.pack("<I", u & 0xFFFFFFFF))[0]


FMAX = 0x7F7FFFFF
SIGN = 0x80000000
# The EE FPU and VU0 round toward zero, as the differential tests run it
# by default (`crates/rlh-game/tests/differential.rs`). `R5900_ROUNDING=
# nearest` rounds to nearest instead (ties to even), as IEEE arithmetic
# does, with the PS2's other rules kept, for checking a rule written in
# plain `f32` operation for operation.
NEAREST = os.environ.get("R5900_ROUNDING", "toward-zero") == "nearest"
if os.environ.get("R5900_ROUNDING", "toward-zero") not in ("toward-zero", "nearest"):
    raise ValueError("R5900_ROUNDING is toward-zero or nearest")


def val(u):
    """The value the EE FPU and VU0 read from a bit pattern: a denormal is a
    signed zero, and the largest exponent is an ordinary number (the PS2 has
    no infinities or NaNs)."""
    u &= 0xFFFFFFFF
    exponent = (u >> 23) & 0xFF
    sign = -1.0 if u & SIGN else 1.0
    if exponent == 0:
        return math.copysign(0.0, sign)
    return sign * math.ldexp(0x800000 | (u & 0x7FFFFF), exponent - 150)


def bits(x):
    """The bit pattern the EE FPU and VU0 give for the exact result x: rounded
    toward zero (or to nearest, `NEAREST`), a magnitude below 2^-126 flushed
    to a signed zero, and one above the largest float clamped to it (audit
    finding 42)."""
    sign = SIGN if math.copysign(1.0, x) < 0 else 0
    if x != x:
        raise Unsupported("NaN result")
    fraction, exponent = math.frexp(abs(x))
    scaled = fraction * (1 << 24)   # exact: [2^23, 2^24)
    mantissa = round(scaled) if NEAREST else int(scaled)
    if mantissa == 1 << 24:
        mantissa, exponent = 1 << 23, exponent + 1
    biased = exponent + 126
    if biased < 1 or not mantissa:
        return sign
    if biased > 254:
        return sign | FMAX
    return sign | biased << 23 | (mantissa & 0x7FFFFF)


def add(a, b):
    """a + b on bit patterns, as the EE FPU's adder does it: the operand with
    the smaller exponent keeps one guard bit below the other's last place
    and drops the rest before the sum is rounded toward zero (matched bit
    for bit against the boot tables in a savestate's RAM, audit finding 42).
    Rounding to nearest (`NEAREST`) adds exactly, as IEEE does."""
    if not NEAREST:
        if (a >> 23 & 0xFF) < (b >> 23 & 0xFF):
            a, b = b, a
        shift = (a >> 23 & 0xFF) - (b >> 23 & 0xFF)
        if shift >= 25:
            b &= SIGN
        elif shift:
            b &= 0xFFFFFFFF << (shift - 1) & 0xFFFFFFFF
    return bits(val(a) + val(b))


def r32f(x):
    """x as the EE FPU would round it (`bits`), as a value."""
    return val(bits(x))


def divide(n, d, nbits, dbits):
    """n / d, given the operands' bit patterns (for a reciprocal square root,
    d is the root and dbits its operand's): a zero divisor gives the largest
    float signed by both operands."""
    if not dbits & 0x7F800000:
        return ((nbits ^ dbits) & SIGN) | FMAX
    return bits(n / d)


def sx(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


class Unsupported(Exception):
    pass


NATIVE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "native")
TARGET = os.environ.get("R5900_TARGET") or os.path.normpath(os.path.join(NATIVE, "..", "..", "..", "target", "r5900"))


def _library():
    """The machine's library, built when missing or older than its sources."""
    lib = os.path.join(TARGET, "release", "libr5900.so")
    sources = [os.path.join(NATIVE, "Cargo.toml")] + glob.glob(os.path.join(NATIVE, "src", "*.rs"))
    if not os.path.exists(lib) or os.path.getmtime(lib) < max(os.path.getmtime(p) for p in sources):
        subprocess.run(["cargo", "build", "--release", "--quiet", "--manifest-path",
                        os.path.join(NATIVE, "Cargo.toml"), "--target-dir", TARGET], check=True)
    return ctypes.CDLL(lib)


class _State(ctypes.Structure):
    """`native/src/lib.rs`'s `State`, field for field."""
    _fields_ = [
        ("r", ctypes.c_uint64 * 32), ("rh", ctypes.c_uint64 * 32),
        ("hi", ctypes.c_uint64), ("lo", ctypes.c_uint64), ("hi1", ctypes.c_uint64), ("lo1", ctypes.c_uint64),
        ("steps", ctypes.c_uint64), ("max_steps", ctypes.c_uint64), ("cov", ctypes.c_uint64),
        ("acc", ctypes.c_double * 4), ("facc", ctypes.c_double), ("q", ctypes.c_double), ("i", ctypes.c_double),
        ("f", ctypes.c_uint32 * 32), ("vf", (ctypes.c_uint32 * 4) * 32), ("vi", ctypes.c_uint32 * 16),
        ("status", ctypes.c_uint32), ("pc", ctypes.c_uint32), ("npc", ctypes.c_uint32), ("target", ctypes.c_uint32),
        ("cov_lo", ctypes.c_uint32), ("cov_hi", ctypes.c_uint32), ("vu_r", ctypes.c_uint32),
        ("fcc", ctypes.c_uint8), ("nearest", ctypes.c_uint8), ("resumed", ctypes.c_uint8), ("pad", ctypes.c_uint8),
        ("msg", ctypes.c_char * 160),
    ]


_LIB = _library()
_LIB.r5900_state_size.restype = ctypes.c_size_t
if _LIB.r5900_state_size() != ctypes.sizeof(_State):
    raise RuntimeError("r5900.py's State differs from native/src/lib.rs's")
_P = ctypes.POINTER(ctypes.c_uint32)
_LIB.r5900_run.argtypes = [ctypes.POINTER(_State), ctypes.c_void_p, ctypes.c_size_t, _P, ctypes.c_size_t, _P, ctypes.c_size_t,
                           ctypes.c_void_p]
_LIB.r5900_scrub_new.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.c_uint32]
_LIB.r5900_scrub_new.restype = ctypes.c_void_p
_LIB.r5900_scrub_free.argtypes = [ctypes.c_void_p]
_LIB.r5900_scrub_set.argtypes = [ctypes.c_void_p, _P, ctypes.c_size_t, _P, ctypes.c_size_t]
_LIB.r5900_memeq.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t]
_LIB.r5900_scrub_pending.argtypes = [ctypes.c_void_p]
_LIB.r5900_scrub_pending.restype = ctypes.c_size_t
_LIB.r5900_step.argtypes = [ctypes.POINTER(_State), ctypes.c_void_p, ctypes.c_size_t, ctypes.c_uint32, ctypes.c_uint32]
# Coverage marks (`R5900.cover`).
RAN, BRANCHED, WENT_ON = 1, 2, 4
NAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
         "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
         "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]


class _Rows:
    """VU0's 32 registers: each row a view of its four words, set from any
    sequence of four."""
    def __init__(self, rows): self._rows = rows
    def __getitem__(self, k): return self._rows[k]
    def __setitem__(self, k, words): self._rows[k][:] = words
    def __len__(self): return 32


def _field(name):
    return property(lambda self: getattr(self._st, name), lambda self, v: setattr(self._st, name, v))


class R5900:
    # The machine's scalar registers, read and written in place.
    hi, lo, hi1, lo1 = _field("hi"), _field("lo"), _field("hi1"), _field("lo1")
    facc, q, i = _field("facc"), _field("q"), _field("i")   # i: VU0's I register
    steps = _field("steps")
    vu_r = _field("vu_r")       # VU0's random register R; `reset` keeps it
    status = _field("status")   # COP0 Status: no interrupts are modelled, so EIE starts clear

    def __init__(self, elf_path, boot=True):
        self.mem = bytearray(RAM)
        with open(elf_path, "rb") as f:
            elf = f.read()
        if elf[:4] != b"\x7fELF":
            raise ValueError("not an ELF executable")
        phoff, = struct.unpack_from("<I", elf, 0x1C)
        phentsize, phnum = struct.unpack_from("<HH", elf, 0x2A)
        for k in range(phnum):
            p_type, off, vaddr, _, filesz, _, _, _ = struct.unpack_from("<8I", elf, phoff + k * phentsize)
            if p_type == 1 and vaddr + filesz <= RAM:    # PT_LOAD
                self.mem[vaddr:vaddr + filesz] = elf[off:off + filesz]
        self.stubs = {}
        self.watch = {}           # pc -> callback run before the instruction
        self._scrub = None        # the native stack scrub (`scrub`), this repository's addition
        self.marks = None         # coverage (`cover`)
        self._st = _State()
        self.reset()
        if boot:
            self.boot_tables()
            self.reset()

    def boot_tables(self):
        """The 2048-step sine, cosine and tangent tables the game fills at
        boot (`trig_tables_init` 0x1b7780: 0x35e740, 0x360748, 0x362750), by
        running that routine. It always rounds as the PS2 does: the tables
        are the game's data, whatever `R5900_ROUNDING` asks of the code under
        test (matched against a savestate's RAM, audit finding 42)."""
        global NEAREST
        nearest, NEAREST = NEAREST, False
        try:
            self.call(0x1B7780)
        finally:
            NEAREST = nearest

    def reset(self):
        """All registers 0, but VU0's constant vf0 (0, 0, 0, 1) and its
        random register R, which outlives a call as the RAM does (load a
        savestate's with `ps2_reference.vu0_random`)."""
        vu_r = self._st.vu_r
        ctypes.memset(ctypes.byref(self._st), 0, ctypes.sizeof(_State))
        self._st.vf[0][3] = 0x3F800000
        self._st.vu_r = vu_r

    # ---- memory
    def _a(self, a):
        a &= 0x1FFFFFFF
        if a + 16 > len(self.mem):
            raise Unsupported(f"address {a:#x} outside RAM")
        return a

    def rd(self, a, n):
        a = self._a(a)
        return int.from_bytes(self.mem[a:a + n], "little")

    def wr(self, a, n, v):
        a = self._a(a)
        self.mem[a:a + n] = (v & ((1 << (8 * n)) - 1)).to_bytes(n, "little")

    def w32(self, a, v): self.wr(a, 4, v)
    def r32(self, a): return self.rd(a, 4)
    def wf(self, a, x): self.wr(a, 4, f2u(x))
    def rf(self, a): return u2f(self.rd(a, 4))

    # ---- registers
    def g(self, i): return self.r[i]
    def s(self, i, v):
        if i: self.r[i] = v & M64
    def s32(self, i, v): self.s(i, sx(v, 32))
    def ff(self, i): return val(self.f[i])
    def fs_(self, i, x): self.f[i] = bits(x)

    # ---- the registers: views of the machine's state, shared without copies
    # (indexing and slices as lists; compare a whole one as list(...))
    r = property(lambda self: self._st.r)            # low 64 bits
    rh = property(lambda self: self._st.rh)          # high 64 bits
    f = property(lambda self: self._st.f)            # FPR bit patterns
    vi = property(lambda self: self._st.vi)

    @property
    def vf(self):
        """VU0's registers' bit patterns; a row takes any four words."""
        return _Rows(self._st.vf)

    @property
    def acc(self):
        return self._st.acc

    @acc.setter
    def acc(self, values):
        self._st.acc[:] = values

    @property
    def fcc(self):
        return bool(self._st.fcc)

    @fcc.setter
    def fcc(self, value):
        self._st.fcc = bool(value)

    def _machine(self, fn, *args):
        """`fn` of the library on the registers and the RAM; Unsupported on
        its code 3."""
        st = self._st
        st.nearest = NEAREST
        buf = (ctypes.c_char * len(self.mem)).from_buffer(self.mem)
        marks = None
        if self.marks is not None and fn is _LIB.r5900_run:
            marks = (ctypes.c_char * len(self.marks)).from_buffer(self.marks)
            st.cov, (st.cov_lo, st.cov_hi) = ctypes.addressof(marks), self._marks_at
        else:
            st.cov, st.cov_lo, st.cov_hi = 0, 0, 0
        try:
            code = fn(ctypes.byref(self._st), ctypes.addressof(buf), len(self.mem), *args)
        finally:
            st.cov = 0
            del buf, marks
        if code == 3:
            raise Unsupported(self._st.msg.decode())
        return code

    # ---- coverage
    def cover(self, lo, hi):
        """Keeps coverage marks for the instructions from `lo` to `hi`, in
        `marks` (a bytearray, one byte each, kept across calls and resets):
        RAN, then BRANCHED and WENT_ON for the ways it left. A delay slot
        is marked RAN only; `step` marks nothing."""
        self.marks = bytearray((hi - lo) // 4)
        self._marks_at = (lo, hi)

    # ---- the swap checker's stack scrub (this repository's addition)
    def scrub(self, entries, readers, dead, window):
        """Clears the `dead` bytes below sp on entry to each of `entries`
        and when that call returns (once per return address and stack
        pointer), and on entry to each of `readers`, inside the machine: as
        `swap_check.StackScrub` and `clear_dead_stack` did through watches,
        in the same order (a return, an entry, a reader), before any watch at
        the same address. `window` (lo, hi): the stack, where the machine
        tracks what it wrote so it zeroes only that."""
        if self._scrub:
            _LIB.r5900_scrub_free(self._scrub)
        self._scrub_args = (entries, readers, dead, window)
        self._scrub = _LIB.r5900_scrub_new(dead, *window)
        entries, readers = sorted(entries), sorted(readers)
        _LIB.r5900_scrub_set(self._scrub, (ctypes.c_uint32 * len(entries))(*entries), len(entries),
                             (ctypes.c_uint32 * len(readers))(*readers), len(readers))

    def rescrub(self):
        """The scrub as `scrub` left it: no returns pending (after the RAM
        was put back to before calls that left some)."""
        if self._scrub:
            self.scrub(*self._scrub_args)

    def scrub_pending(self):
        return _LIB.r5900_scrub_pending(self._scrub) if self._scrub else 0

    def __del__(self):
        if getattr(self, "_scrub", None):
            _LIB.r5900_scrub_free(self._scrub)
            self._scrub = None

    def same_memory(self, other, n):
        """Whether this machine's first `n` bytes of RAM are the other's (a
        memcmp in the library: this repository's addition)."""
        a = (ctypes.c_char * len(self.mem)).from_buffer(self.mem)
        b = (ctypes.c_char * len(other.mem)).from_buffer(other.mem)
        try:
            return bool(_LIB.r5900_memeq(ctypes.addressof(a), ctypes.addressof(b), n))
        finally:
            del a, b

    # ---- running
    def call(self, addr, regs=None, fregs=None, max_steps=2_000_000):
        self.s(29, STACK_TOP)
        self.s(31, RETURN)
        self.s(28, 0x416F70)
        for k, v in (regs or {}).items():
            self.s(NAMES.index(k), v)
        for k, v in (fregs or {}).items():
            self.fs_(k, v)
        self._go(addr, max_steps)
        return self

    def interrupt(self, addr, a0, stack, max_steps=2_000_000):
        """Runs `addr(a0)` as an interrupt handler between two instructions
        of a run (from a watch): every register is saved and put back after,
        and the handler runs on its own stack below `stack` (this
        repository's addition, for the DMA handlers of the draw pass)."""
        saved = type(self._st).from_buffer_copy(self._st)
        try:
            self.s(29, stack)
            self.s(31, RETURN)
            self.s(4, a0)
            self._st.steps = 0      # its own step budget; the run's count comes back after
            self._go(addr, max_steps)
        except Unsupported as x:
            raise Unsupported(f"{x} at {self._st.pc:#x}, in the handler at {addr:#x}") from None
        finally:
            ctypes.memmove(ctypes.byref(self._st), ctypes.byref(saved), ctypes.sizeof(saved))

    def _go(self, addr, max_steps):
        st = self._st
        st.pc, st.npc, st.resumed, st.max_steps = addr, addr + 4, 0, max_steps
        while True:
            watch = sorted(self.watch)
            stubs = sorted(self.stubs)
            code = self._machine(_LIB.r5900_run, (ctypes.c_uint32 * len(watch))(*watch), len(watch),
                                 (ctypes.c_uint32 * len(stubs))(*stubs), len(stubs), self._scrub)
            pc = st.pc
            if code == 0:
                return
            if code == 1:          # a watched address: its callback, then on
                self.watch[pc](self)
                st.resumed = 1
                continue
            res = self.stubs[pc]   # a stub: its results, then back to the caller
            if callable(res):
                res(self)
            else:
                for k, v in res.items():
                    if isinstance(k, int): self.fs_(k, v)
                    else: self.s(NAMES.index(k), v)
            st.pc, st.npc, st.resumed = self.r[31] & 0xFFFFFFFF, (self.r[31] & 0xFFFFFFFF) + 4, 0

    def step(self, i, pc):
        """One instruction: None, a branch target, or "skip" (a likely
        branch not taken)."""
        code = self._machine(_LIB.r5900_step, i, pc)
        return [None, self._st.target, "skip"][code]
