"""swap_check.py SRC.c [SRC.c ...] [--state NAME ...] [--updates N]: checks
decompiled functions by replaying real play with them in place of the
original's.

1. Builds each SRC with the game's compiler settings (`build.sh`) and links
   them together at 0x02000000, past the PS2's 32 MB (`link`). Every name the object leaves
   undefined gets its address from the headers' `AT(...)` (`include/`), or
   from the Ghidra export (the port's local-reference/ghidra-symbols.json).
2. Every function SRC defines that the export names is swapped: a `j` to the
   new code and a `nop` over the original's first two instructions, so every
   caller, through a function pointer too, lands in the new code.
3. Each savestate is loaded into two interpreters, the original and the
   swapped one, and both run the game's level update (`level_change`
   0x1adc70) once per update. The savestates are the owner's (`NAME`, in
   ../RLH work/savestates/) and the snapshots of recorded playthroughs
   (`RUN/NAME`, in ../RLH work/playthrough traces/RUN.states/), which press
   the player's input from the run's trace (`replay_trace.Input`). After each update the RAM below 32 MB (the
   8 patched bytes aside) and `v0` must be equal; the first difference is
   reported by update and by what holds the differing bytes. VU0's random
   register R (loaded from the savestate) must be equal too. The game's
   debug printf is a sink (`replay_trace.prepare`).
4. The original machine keeps coverage marks over the original functions:
   the instructions no replay ran and the conditional branches that went
   only one way are listed, merged over the savestates.

Verdict: SAME (equal everywhere, and reached), DIFFERS (a difference, or the
new code stopped where the original didn't), UNREACHED (equal, but no replay
ran the function: nothing was checked). Exit status 0, 1, 2.

Several SRCs are a batch: all swapped in at once, for the price of one
check (the replays are the cost, not the functions). If it differs, the
files are halved over the cases that differed soonest, each replayed only
to the update it differed in, until the ones to blame are found; the
others are then replayed over every case that differed, in full, and split
again if they still differ. Each file gets its own verdict; the
batch's is the worst of them.

Never runs a held-out savestate (the port's scripts/expected.toml,
[holdout]): it refuses one by name.
"""
import argparse
import bisect
import glob
import gzip
import json
import multiprocessing
import os
import re
import struct
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

# numpy's OpenBLAS otherwise starts a thread per core in every worker, which then spin idle (12% of a replay's
# time, 2026-11-09): nothing here multiplies matrices
os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")
import numpy as np  # noqa: E402

from paths import REPO, ELF, HERE, MAIN, R5900
import elf_fix

sys.path.insert(0, R5900)   # the port's interpreter (port.py)
sys.path.insert(0, os.path.join(REPO, "scripts"))
import r5900  # noqa: E402
import ps2_reference  # noqa: E402
import rlh_trace  # noqa: E402
import expected  # noqa: E402
import replay_trace  # noqa: E402

ROOT = os.path.dirname(HERE)
INCLUDE = os.path.join(ROOT, "include")
STATES = os.path.join(os.path.dirname(MAIN), "RLH work", "savestates")   # beside the main checkout (paths.MAIN)
RUNS = os.path.join(os.path.dirname(MAIN), "RLH work", "playthrough traces")
PADS = os.path.join(MAIN, "build", "pads")    # each run's input, cached from its trace; one cache for every tree
SYMBOLS = os.path.join(REPO, "local-reference", "ghidra-symbols.json")

PS2_RAM = 0x02000000
CODE_AT, CODE_END = 0x02000000, 0x02100000   # the swapped-in code
r5900.RAM = 0x02200000                       # the PS2's 32 MB, then the new code and the stack
r5900.STACK_TOP = 0x021F0000
GP = 0x416F70                                # gp, set by the entry point at 0x10005c
LEVEL_UPDATE = 0x1ADC70                      # level_change: one update of the level
FRAME_DRAW = 0x1AD7F8                        # frame_draw_world: the draw pass game_main_tick runs after it
VBLANK_WAIT = 0x1D0B18                       # brightness_apply's loop until two vblanks have passed
VBLANKS = 0x41066C                           # the vblank count (the interrupt handler's)
FRAME_PACING = 0x24D058                      # rwsky_dma_wait_frame_pacing: waits while done + 1 < queued
FRAMES_DONE, FRAMES_QUEUED = 0x416F70 - 0x6150, 0x416F70 - 0x612C   # its two counters (DMA-end interrupt's; inferred)
# Each update also runs the draw pass (SWAP_DRAW=0: not), as game_main_tick does
# (verified: level_change, then frame_draw_world), on an interpreter with
# the PS2's hardware registers and scratchpad as memory (r5900 IO_AT).
DRAW = os.environ.get("SWAP_DRAW", "1") != "0"
if DRAW:
    r5900.RAM = 0x02220000
DMAC_HANDLER = 0x24B240                      # rwsky_dmac_interrupt_handler(channel): VIF1 (1) and GIF (2) done
VBLANK_HANDLER = 0x24BCA0                    # rwsky_vblank_start_handler(2): flips, then lets the queue on
RECLAIM = 0x24AFE8                           # rwsky_dma_reclaim_completed: RenderWare waits on the DMA here
KICK = 0x24C6D0                              # rwsky_dma_flush_and_kick: and here (rw_sky2_pool_destroy_all_entries spins on it)
DMA_BUSY = GP - 0x5BAC                       # RenderWare's: a queue entry's transfer is under way (verified: the handler clears it)
DMA_PAIRED = GP - 0x6148                     # and a GIF transfer started beside it (a 'B' entry; verified)
DMA_HEAD = GP - 0x60D0                       # the queue entry being sent (verified)
FLIP_WAIT = GP - 0x6134                      # set by a frame's end packet, cleared by the vblank (verified)
IO_AT = 0x02200000                           # the EE's registers in the interpreter's memory (r5900 IO_AT)
D_STAT = IO_AT + 0xE010                      # the DMA status register there
INT_STACK = 0x021FFF00                       # the handlers' stack: past the stack window, not compared
SPR_AT, SPR_SIZE = 0x02212000, 0x4000        # the 16 KB scratchpad (0x70000000) in the interpreter's memory
# (the port's r5900 native/src/lib.rs, SPR_AT). The draw pass builds its packets there; compared with the RAM since
# 2026-11-11 (before, a packet built wrong in the scratchpad passed: the writing run's batch w13 found two).
DMA_LOG_AT = 0x02216000                      # what the DMA channels were given to send: a running hash of each
# transfer's data as it starts, then a count (the port's r5900 native/src/lib.rs, DMA_LOG_AT). A transfer ends as it
# starts and the game reuses its buffers, so the memory after an update doesn't hold what was sent: a packet word
# built wrong passed both compares above (2026-11-12, a deliberate fault in fx_static_node_render). Compared too.
DMA_MASK_AT = DMA_LOG_AT + 16 + 2 * 1024 * 16  # after the log's records: values the log hashes as 0 (a count, then
# [low, high) pairs; the port's r5900 DMA_MASK_AT). Set to the swapped code, old and new, and the stack: the game copies
# a saved return address into data that it then sends (2026-11-12: weapon_message, a 660 KB upload holding one), and
# that word can't be the same on the two machines; the RAM compare excuses it (return_addresses_alike).
MAX_STEPS = 50_000_000
MODE = 0x41045C                              # the front-end mode: 0 play, 2 a menu is up and the world waits
CODE = (0x100000, 0x29C1AC)                  # game code to 0x1eb748, then the libraries
BSS_END = 0x5236A4                           # the executable's last section; the heap follows
DISCARD = (".reginfo", ".mdebug", ".pdr", ".comment", ".MIPS.abiflags", ".gnu.attributes")
J, NOP = 0x08000000, 0


# ---- names

def slurp(path, binary=False):
    with open(path, "rb" if binary else "r") as f:
        return f.read()


AT_RE = re.compile(r"([^;{}]*?)\bAT(?:_ABS|_FN)?\(\s*(0x[0-9A-Fa-f]+)\s*\)")
AT_ONLY = re.compile(r"\bAT(?:_ABS|_FN)?\(\s*(0x[0-9A-Fa-f]+)\s*\)")


def at_declarations(text):
    """AT_RE.findall(text), without its lazy prefix's search from every position (a quarter of a second over the
    headers, on every match_check.py run): each statement's text up to an AT(...), and the address."""
    out = []
    for part in re.split(r"[;{}]", text):
        if "AT" in part:
            prev = 0
            for m in AT_ONLY.finditer(part):
                out.append((part[prev:m.start()], m.group(1)))
                prev = m.end()
    return out
# OWN(address, type name);  a global of the original's own file (include/rlh.h), in a src file
OWN_RE = re.compile(r"\bOWN\(\s*(0x[0-9A-Fa-f]+)\s*,([^;{}]*)\)\s*;")


def declared_name(decl):
    """The name a declaration declares: `(*name)` for a function pointer,
    `name(...)` for a function, else the last identifier once array sizes
    are dropped."""
    m = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", decl)
    if m:
        return m.group(1)
    m = re.search(r"([A-Za-z_]\w*)\s*\([^()]*\)\s*$", decl)
    if m:
        return m.group(1)
    m = re.search(r"([A-Za-z_]\w*)\s*$", re.sub(r"\[[^\]]*\]", " ", decl))
    return m.group(1) if m else None


def header_addresses(include=INCLUDE):
    """{name: address} of every `AT(...)` in the headers; one each."""
    found = {}
    for path in sorted(glob.glob(os.path.join(include, "**", "*.h"), recursive=True)):
        text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", slurp(path), flags=re.S)
        text = re.sub(r"^\s*#.*$", " ", text, flags=re.M)   # rlh.h's own #define AT
        if OWN_RE.search(text):
            raise SystemExit(f"{path}: OWN(...) belongs in the file whose data it is, not a header")
        for decl, addr in at_declarations(text):
            name = declared_name(decl)
            if not name:
                raise SystemExit(f"{path}: no name before AT({addr})")
            if name in found:
                raise SystemExit(f"{name} has AT twice: {found[name][1]} and {path}")
            found[name] = (int(addr, 16), path)
    return {n: a for n, (a, _) in found.items()}


class Symbols:
    """The export's functions and data, and the headers' addresses."""
    def __init__(self, path=SYMBOLS, include=INCLUDE):
        sym = json.loads(slurp(path))
        self.functions = sorted((a, n) for a, n in sym["functions"])
        self.starts = [a for a, _ in self.functions]
        self.function = {}
        for a, n in self.functions:
            self.function.setdefault(n, a)
        self.data = {}
        for a, s, n in sym["data"]:
            if a >= 0x100000 and not n.startswith("DAT_"):
                self.data.setdefault(n, a)
        self.ours = header_addresses(include)
        spots = {a: (s, "unnamed data" if n.startswith("DAT_") else n)
                 for a, s, n in sorted(sym["data"]) if a >= 0x100000}
        for n, a in self.ours.items():
            spots[a] = (None, n)       # its size: up to the next known spot
        self.spots = sorted((a, s, n) for a, (s, n) in spots.items())
        self.spot_at = [a for a, _, _ in self.spots]
        self.spots = [(a, s if s is not None else (self.spot_at[k + 1] - a if k + 1 < len(self.spots) else 1), n)
                      for k, (a, s, n) in enumerate(self.spots)]

    def address(self, name):
        for table in (self.ours, self.function, self.data):
            if name in table:
                return table[name]
        return None

    def end(self, start):
        """Where the function at `start` ends: the next one's start."""
        k = bisect.bisect_right(self.starts, start)
        return self.starts[k] if k < len(self.starts) else CODE[1]

    def code_name(self, addr):
        k = bisect.bisect_right(self.starts, addr) - 1
        a, n = self.functions[k]
        return n + (f"+{addr - a:#x}" if addr != a else "")

    def data_name(self, addr):
        k = bisect.bisect_right(self.spot_at, addr) - 1
        if k < 0:
            return None
        a, s, n = self.spots[k]
        off = f"+{addr - a:#x}" if addr != a else ""
        inside = addr < a + max(s, 1)
        if n == "unnamed data":
            return f"unnamed data {a:#x}{off}" if inside else n
        return n + off if inside else f"unnamed data (after {n})"


class Heap:
    """Names heap addresses by the actor whose record holds them (inferred:
    the nearest actor, or animation record, at or below the address)."""
    ACTOR_SPAN, ANIM_SPAN = 0x600, 0x80

    def __init__(self, e):
        class Mem:
            def read32_many(_, xs): return [e.r32(a) for a in xs]
        bases = []
        for kind, a in rlh_trace.listed(Mem()):
            bases.append((a, self.ACTOR_SPAN, f"actor {a:#x} (kind {kind})"))
            anim = e.r32(a + 0xD0)
            if rlh_trace.pointer(anim):
                bases.append((anim, self.ANIM_SPAN, f"animation record of actor {a:#x} (kind {kind})"))
        self.bases = sorted(bases)
        self.at = [b[0] for b in self.bases]

    def name(self, addr):
        k = bisect.bisect_right(self.at, addr) - 1
        if k >= 0:
            a, span, n = self.bases[k]
            if addr - a < span:
                return f"{n} +{addr - a:#x}"
        return "heap"


def place(addr, symbols, heap):
    if addr < CODE[0]:
        return "low memory (kernel)"
    if addr < CODE[1]:
        return "code " + symbols.code_name(addr)
    if addr < BSS_END:
        return symbols.data_name(addr)
    return heap.name(addr)


# ---- building and linking

def own_addresses(src):
    """{name: address} of the file's OWN(...) globals (include/rlh.h)."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", slurp(src), flags=re.S)
    text = re.sub(r"^\s*#.*$", " ", text, flags=re.M)
    found = {}
    for addr, decl in OWN_RE.findall(text):
        name = declared_name(decl)
        if not name or name in found:
            raise SystemExit(f"{src}: OWN({addr}) " + ("names nothing" if not name else f"twice for {name}"))
        found[name] = int(addr, 16)
    return found


def nm(obj):
    """[(name, kind)] of the object's symbols: kind U undefined, else defined."""
    out = subprocess.run(["mips-linux-gnu-nm", obj], capture_output=True, text=True, check=True).stdout
    return [(p[-1], p[-2]) for p in (line.split() for line in out.splitlines()) if len(p) >= 2]


def link(srcs, symbols, work):
    """Builds every source in SRCS (one path, or a list: a batch) and links
    them together; returns ({name: (new, original)}, [(addr, bytes)],
    {src: [names it swaps]}). A name one file calls and another defines is
    the new definition; every other undefined name is the game's."""
    srcs = [srcs] if isinstance(srcs, str) else list(srcs)
    objs, undefined, defined, files, own = [], set(), {}, {}, {}
    for k, src in enumerate(srcs):
        if re.search(r"\b(FUN|DAT)_[0-9a-fA-F]{6,8}\b", slurp(src)):
            raise SystemExit(f"{src}: Ghidra's FUN_/DAT_ names (AGENTS.md): name the thing")
        for n, a in own_addresses(src).items():
            if own.get(n, a) != a or symbols.address(n) not in (None, a):
                raise SystemExit(f"{src}: OWN {n} at {a:#x}, but it is at {own.get(n) or symbols.address(n):#x} elsewhere")
            own[n] = a
        obj = os.path.join(work, f"new{k}.o")
        if subprocess.run([os.path.join(HERE, "build.sh"), src, obj]).returncode:
            raise SystemExit(f"{src}: does not build")
        elf_fix.fix(obj)
        objs.append(obj)
        syms = nm(obj)
        undefined |= {n for n, kind in syms if kind == "U"}
        mine = {n: kind for n, kind in syms if kind != "U"}
        clash = [n for n, kind in mine.items() if kind in "DBCRGS" and symbols.address(n) is not None]
        if clash:
            raise SystemExit(f"{src}: defines the game's own data (declare it extern): " + ", ".join(clash))
        files[src] = [n for n, kind in mine.items() if kind == "T" and n in symbols.function]
        if not files[src]:
            raise SystemExit(f"{src}: defines none of the export's functions")
        twice = [n for n in files[src] if n in defined]
        if twice:
            raise SystemExit(f"{src}: defined in another file of the batch too: " + ", ".join(twice))
        defined.update({n: kind for n, kind in mine.items() if kind in "TDBCRGS"})
    swapped = [n for names in files.values() for n in names]
    if len(objs) > 1:
        # One file's reference to a game function another file of the batch
        # defines goes to the original's address, as it would alone: its
        # entry jumps to the new code, and a stored function pointer stays
        # the game's (a body's callbacks held the new code's addresses).
        for obj, src in zip(objs, srcs):
            subprocess.run(["mips-linux-gnu-objcopy"] + [f"-L{n}" for n in files[src]] + [obj], check=True)
            elf_fix.fix(obj)
    undefined = sorted(n for n in undefined if n not in defined or n in swapped)
    where = lambda n: own.get(n, symbols.address(n))
    missing = [n for n in undefined if where(n) is None]
    if missing:
        raise SystemExit("no address for: " + ", ".join(missing)
                         + "\n(declare it in include/ with AT(...), or use the export's name)")
    script = os.path.join(work, "new.ld")
    with open(script, "w") as f:
        f.write(f"SECTIONS {{\n  . = {CODE_AT:#x};\n"
                "  .text : { *(.text) *(.text.*) }\n"
                "  .rodata : { *(.rodata) *(.rodata.*) *(.rdata) *(.lit4) *(.lit8) }\n"
                "  .data : { *(.data) *(.sdata) }\n"
                "  .bss : { *(.bss) *(.sbss) *(.scommon) *(COMMON) }\n"
                "  /DISCARD/ : { " + " ".join(f"*({s})" for s in DISCARD) + " }\n}\n"
                f"_gp = {GP:#x};\n")
        for n in undefined:
            f.write(f"{n} = {where(n):#x};\n")
    out = os.path.join(work, "new.elf")
    r = subprocess.run(["mips-linux-gnu-ld", "-EL", "-T", script, "-o", out] + objs, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("link failed (a gp-relative reference to the file's own data?):\n" + r.stderr)
    table = {}
    for line in subprocess.run(["mips-linux-gnu-nm", out], capture_output=True, text=True, check=True).stdout.splitlines():
        a, kind, n = line.split()
        if n in swapped and kind in "Tt" and CODE_AT <= int(a, 16) < CODE_END:
            table[n] = (int(a, 16), symbols.function[n])
    return table, segments(out), files


def segments(path):
    """[(address, bytes)] of the linked file's loaded segments (bss as zeros)."""
    elf = slurp(path, True)
    phoff, = struct.unpack_from("<I", elf, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", elf, 0x2A)
    out = []
    for k in range(phnum):
        p_type, off, vaddr, _, filesz, memsz, _, _ = struct.unpack_from("<8I", elf, phoff + k * phentsize)
        if p_type == 1 and memsz:
            if not (CODE_AT <= vaddr and vaddr + memsz <= CODE_END):
                raise SystemExit(f"segment at {vaddr:#x}+{memsz:#x} outside {CODE_AT:#x}-{CODE_END:#x}")
            out.append((vaddr, elf[off:off + filesz] + bytes(memsz - filesz)))
    return out


# ---- replaying

def interrupts(m, vblank=False):
    """The interrupts the PS2 would have taken by now: each DMA channel the
    draw pass started has finished (the interpreter set its D_STAT bit), so
    RenderWare's DMAC handler runs for it, which may start the next; and,
    when a frame's end has been sent (or `vblank`), a vblank comes and its
    handler runs. Both run until nothing more is pending, on their own
    stack, zeroed before each so both machines see the same."""
    vblanks = 0
    for _ in range(100_000):
        stat = int.from_bytes(m.mem[D_STAT:D_STAT + 4], "little")
        ch = 1 if stat & 2 else 2 if stat & 4 else 0
        if ch:
            m.mem[D_STAT:D_STAT + 4] = (stat & ~(1 << ch)).to_bytes(4, "little")
            handler = DMAC_HANDLER
        elif (vblank or m.r32(FLIP_WAIT)) and vblanks < 4:
            vblank, vblanks, ch, handler = False, vblanks + 1, 2, VBLANK_HANDLER
        else:
            return
        m.mem[INT_STACK - 0x4000:INT_STACK] = bytes(0x4000)
        m.interrupt(handler, ch, INT_STACK, max_steps=MAX_STEPS)
    raise r5900.Unsupported("interrupts never settle")


def dma_in_flight(m):
    """A savestate taken while a transfer was under way: the RAM says so
    but the registers start at zero, so the transfer finishes as the replay
    starts: its channel's CHCR as a transfer the head entry's kind ends
    (chain or normal) and its D_STAT bit set, and the GIF's beside it."""
    if not m.r32(DMA_BUSY):
        return
    entry = m.r32(m.r32(DMA_HEAD))
    done = 0xF0000005 if entry & 0x300 == 0x100 else 0x1
    channels = {entry & 0xF} | ({2} if m.r32(DMA_PAIRED) else set())
    stat = int.from_bytes(m.mem[D_STAT:D_STAT + 4], "little")
    for ch in channels & {1, 2}:
        chcr = IO_AT + (0x9000 if ch == 1 else 0xA000)
        m.mem[chcr:chcr + 4] = done.to_bytes(4, "little")
        stat |= 1 << ch
    m.mem[D_STAT:D_STAT + 4] = stat.to_bytes(4, "little")


def frames_drawn(m):
    """No interrupt counts a frame's DMA done in the replay: the frames
    queued are done, as far as rwsky_dma_wait_frame_pacing waits."""
    queued = m.r32(FRAMES_QUEUED)
    if m.r32(FRAMES_DONE) + 1 < queued:
        m.w32(FRAMES_DONE, queued - 1)


def machine(ram, vu_r):
    e = r5900.R5900(ELF, boot=False)
    e.mem[:PS2_RAM] = ram
    e = replay_trace.prepare(e, vu_r)
    if DRAW:
        def vblank_wait(m):          # two vblanks pass
            interrupts(m, vblank=True)
            m.w32(VBLANKS, max(2, m.r32(VBLANKS)))

        def pacing(m):
            interrupts(m)
            frames_drawn(m)
        e.watch[VBLANK_WAIT] = vblank_wait
        e.watch[FRAME_PACING] = pacing
        e.watch[RECLAIM] = interrupts
        e.watch[KICK] = interrupts
        dma_in_flight(e)
    return e


def state_path(state):
    """A savestate's file: NAME is one of the owner's savestates (STATES),
    RUN/NAME a snapshot of a recorded playthrough (RUNS/RUN.states/NAME)."""
    run, _, name = state.rpartition("/")
    if run:
        return os.path.join(RUNS, run + ".states", name + ".p2s")
    return os.path.join(STATES, state + ".p2s")


def run_trace(run):
    return next((p for p in (os.path.join(RUNS, run + ext) for ext in (".jsonl.gz", ".jsonl"))
                 if os.path.exists(p)), None)


def run_input(run):
    """A playthrough's recorded input and menus (`replay_trace.Input`):
    ({update: pad hex}, {update: screen stack}), empty when its trace has
    none; cached in build/pads/ by the trace's size and time, as the whole
    trace takes about 10 s to read."""
    trace = run_trace(run)
    if not trace:
        return {}, {}
    st = os.stat(trace)
    key = f"{st.st_size}-{int(st.st_mtime)}"
    cache = os.path.join(PADS, run + ".json")
    try:
        with open(cache) as f:
            got = json.load(f)
        if got["key"] == key:
            return ({int(u): h for u, h in got["pads"].items()},
                    {int(u): s for u, s in got["menus"].items()})
    except (OSError, ValueError, KeyError):
        pass
    opener = gzip.open if trace.endswith(".gz") else open
    with opener(trace, "rt") as f:
        rows = [{k: r[k] for k in ("u", "pad", "screens") if k in r} for r in map(json.loads, f)]
    pads, menus = replay_trace.pads_of(rows), replay_trace.menus_of(rows)
    os.makedirs(PADS, exist_ok=True)
    tmp = f"{cache}.{os.getpid()}.tmp"
    with open(tmp, "w") as f:
        json.dump({"key": key, "pads": pads, "menus": menus}, f)
    os.replace(tmp, cache)
    return pads, menus


def state_case(state):
    """A savestate replayed through the level update. `v0`: whether the
    entry's result is compared (a synthetic case of a void function sets
    it false). `run`: the playthrough whose input it presses."""
    return {"name": state, "state": state, "run": state.rpartition("/")[0] or None,
            "entry": LEVEL_UPDATE, "regs": {}, "v0": True}


def case_start(case):
    """A case's starting RAM and VU0 random register: its savestate's, or
    for a synthetic case (no `state`) the executable's after the boot
    tables, with R at 1.0."""
    if case.get("state"):
        path = state_path(case["state"])
        return replay_trace.state_ram(path), ps2_reference.vu0_random(path)
    return bytes(r5900.R5900(ELF, boot=True).mem[:PS2_RAM]), 0x3F800000


def case_input(e, case, recorded=None):
    """The recorded input pressed on `e` for a playthrough's snapshot
    (`replay_trace.Input`, from the snapshot's own update on, menus
    followed), or None. `recorded`: `run_input`'s, when already read."""
    if not case.get("run"):
        return None
    pads, menus = recorded or run_input(case["run"])
    pressed = replay_trace.Input(e, {}, menus)
    pressed.pads = {u: bytes.fromhex(h) for u, h in pads.items() if pressed.u < u <= pressed.u + 100_000}
    return pressed


def paused(e, mode0, pressed=None):
    """Whether the game paused during a replay without recorded input: the
    front-end mode went to 2 (a menu up) from something else. Nothing then
    closes it (the input that would is the player's), and the world waits,
    so the replay ends there. With recorded input the replay goes on, the
    menu closed where the PS2 closed it (`replay_trace.Input.follow`)."""
    return pressed is None and mode0 != 2 and e.r32(MODE) == 2


def update(e, case, pressed=None):
    """One call of the case's entry; None, or the message it stopped on."""
    if pressed:
        pressed.next()
    e.reset()
    try:
        e.call(case["entry"], regs=case["regs"], max_steps=MAX_STEPS)
    except r5900.Unsupported as x:
        return str(x) or "stopped"
    if DRAW and case["entry"] == LEVEL_UPDATE and not getattr(e, "draw_stop", None):
        draw(e)
    return None


def draw(e):
    """The draw pass after an update. Where the interpreter can't follow it
    (the disc and sound reads it waits on, mostly), the RAM goes back to how
    the update left it and the case goes on without drawing, as when
    SWAP_DRAW=0: `e.draw_stop` says where. The two machines decide
    alike unless their code behaves differently, which the RAM then shows."""
    # The RAM as the update left it, in a buffer kept from one update to the next: a new 32 MB bytes each update
    # cost 24 ms of a replay's 77 (2026-11-09), almost all of it the allocation, not the copy.
    v0, before = e.r[2], getattr(e, "draw_backup", None)
    if before is None or len(before) != len(e.mem):
        before = e.draw_backup = bytearray(len(e.mem))
    before[:] = e.mem
    try:
        e.reset()
        e.call(FRAME_DRAW, max_steps=MAX_STEPS)
        interrupts(e, vblank=True)   # the frame's DMA finishes before the next update
    except r5900.Unsupported as x:
        e.mem[:] = before
        e.rescrub()
        e.draw_stop = f"{str(x) or 'stopped'} (update {e.r32(replay_trace.UPDATES)})"
    e.r[2] = v0        # the update's result, as the checker compares it


def ranges(idx, gap=4):
    """Byte indices grouped into word-aligned [lo, hi) ranges, joined across
    small gaps."""
    out = []
    for i in idx.tolist():
        lo, hi = i & ~3, (i & ~3) + 4
        if out and lo - out[-1][1] <= gap:
            out[-1][1] = max(out[-1][1], hi)
        else:
            out.append([lo, hi])
    return out


def describe(orig, swap, symbols, limit=16, idx=None):
    a = np.frombuffer(orig.mem, np.uint8, count=PS2_RAM)
    b = np.frombuffer(swap.mem, np.uint8, count=PS2_RAM)
    if idx is None:
        idx = np.flatnonzero(a != b)
    rs = ranges(idx)
    heap = Heap(orig)
    lines = []
    for lo, hi in rs[:limit]:
        n = min(hi - lo, 16)
        more = "..." if hi - lo > n else ""
        lines.append(f"{lo:#x} {place(lo, symbols, heap)} ({hi - lo} bytes): "
                     f"original {bytes(orig.mem[lo:lo + n]).hex(' ')}{more}, "
                     f"swapped {bytes(swap.mem[lo:lo + n]).hex(' ')}{more}")
    if len(rs) > limit:
        lines.append(f"... {len(rs) - limit} more ranges, {int((a != b).sum())} bytes in all")
    return lines


DMA_RECORDS = 1024   # the log's last transfers, one record each (the port's r5900: DMA_RECORDS)


def first_dma_difference(orig, swap, count):
    """Which of the last DMA_RECORDS transfers first sent other data: its number, channel (1 VIF1, 2 GIF), where
    it started in memory (a chain's first tag) and its size, and the original's CHCR, QWC, MADR and TADR."""
    lo = max(0, count - DMA_RECORDS)
    for k in range(lo, count):
        at = DMA_LOG_AT + 16 + 16 * (k % DMA_RECORDS)
        ro, rs = struct.unpack_from("<QII", orig.mem, at), struct.unpack_from("<QII", swap.mem, at)
        if ro != rs:
            chcr, qwc, madr, tadr = struct.unpack_from("<IIII", orig.mem, at + 16 * DMA_RECORDS)
            return (f"first differing transfer: number {k} of {count}, channel {ro[2] & 15}, from {ro[1]:#x} "
                    f"({ro[2] >> 4} quadwords; swapped {rs[2] >> 4}), CHCR {chcr:#x} QWC {qwc} MADR {madr:#x} "
                    f"TADR {tadr:#x}")
    return f"(the first differing transfer is before the last {DMA_RECORDS})" if count > DMA_RECORDS else None


def describe_spr(orig, swap, limit=8):
    """The scratchpad's differing ranges, as `describe` gives the RAM's."""
    a = np.frombuffer(orig.mem, np.uint8, count=SPR_SIZE, offset=SPR_AT)
    b = np.frombuffer(swap.mem, np.uint8, count=SPR_SIZE, offset=SPR_AT)
    rs = ranges(np.flatnonzero(a != b))
    lines = []
    for lo, hi in rs[:limit]:
        n = min(hi - lo, 16)
        more = "..." if hi - lo > n else ""
        at = SPR_AT + lo
        lines.append(f"scratchpad {0x70000000 + lo:#x} ({hi - lo} bytes): "
                     f"original {bytes(orig.mem[at:at + n]).hex(' ')}{more}, "
                     f"swapped {bytes(swap.mem[at:at + n]).hex(' ')}{more}")
    if len(rs) > limit:
        lines.append(f"... {len(rs) - limit} more scratchpad ranges, {int((a != b).sum())} bytes in all")
    return lines


DEAD_STACK = 0x10000   # bytes below sp cleared when a checked function returns
# The stack, where the native scrub tracks what was written (sp starts at
# STACK_TOP each update; a clear outside it zeroes everything, as before).
STACK_WINDOW = (r5900.STACK_TOP - 0x100000, r5900.STACK_TOP + 0x100)
# SWAP_PY_SCRUB=1: the scrub in Python, through watches (the old way, kept
# to compare with: the memory after every update must be the same).
PY_SCRUB = os.environ.get("SWAP_PY_SCRUB") == "1"
# Original functions that read stack nothing wrote: the dead stack is
# cleared on entry to each, on both machines, so what they read can't
# depend on the frame sizes of the (checked) functions that ran before.
GARBAGE_READERS = {
    0x1ADB98: "sound_listener_from_camera",   # copies camera_rotation's unwritten pad words (verified)
    0x147D60: "weapon_eject_shell",             # passes actor_create a template on its stack it fills only in part (verified)
    0x1908B8: "actor_joint_world_position",     # hands RwFrameTransform a stack matrix whose pad words it never writes (verified, 2026-11-07)
    0x146AD8: "weapon_lock_on",                 # on a water hit, hands impact_sparks a stack vector it never writes (verified, 2026-11-12: research/recheck/weapon-lock-on-garbage.md)
}


class StackScrub:
    """Clears the dead stack (below sp) each time one of the checked
    functions is entered and returns, on both machines alike. The game reads stack it
    never wrote: `sound_listener_from_camera` 0x1adb98 copies the three pad
    words `camera_rotation` 0x1a0538 leaves unwritten into the listener's
    matrix (verified, 2026-11-06). What they hold is whatever the last
    deeper call left, so a swapped function with another frame layout
    changes them though it behaves the same. Cleared, both machines read
    zeros there; correct code never reads below sp, so nothing else
    changes."""

    def __init__(self, e, entries):
        self.e, self.pending, self.chained = e, {}, {}
        for addr in entries:
            self.hook(addr, self.enter)

    def hook(self, addr, fn):
        prior = self.e.watch.get(addr)
        if prior:
            self.chained[addr] = prior
            self.e.watch[addr] = lambda m, fn=fn, prior=prior: (fn(m), prior(m))
        else:
            self.e.watch[addr] = fn

    def enter(self, m):
        """A call: its return is watched, once per (return address, sp).
        A tail call from one checked function to another (`j`, the same
        return and the same frame: holo_target_update to holo_target_lower)
        and the original's entry jumping to the new code are the same call,
        so they count once, on both machines alike."""
        ra, sp = m.r[31] & 0xFFFFFFFF, m.r[29] & 0xFFFFFFFF
        m.mem[sp - DEAD_STACK:sp] = bytes(DEAD_STACK)   # and on entry: what its callees read unwritten
        if ra in self.pending:
            if sp not in self.pending[ra]:
                self.pending[ra].append(sp)
            return
        self.pending[ra] = [sp]
        self.hook(ra, lambda m, ra=ra: self.leave(m, ra))

    def leave(self, m, ra):
        sp = m.r[29] & 0xFFFFFFFF
        m.mem[sp - DEAD_STACK:sp] = bytes(DEAD_STACK)
        frames = self.pending[ra]
        frames.remove(sp) if sp in frames else frames.pop()
        if not frames:
            del self.pending[ra]
            prior = self.chained.pop(ra, None)
            if prior:
                m.watch[ra] = prior
            else:
                del m.watch[ra]


STORES = {0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x39, 0x3D, 0x3E, 0x3F, 0x1F}   # sb .. sd, swc1, sdc1, sqc2, sq


def frameless(words):
    """Whether code makes no call and stores nothing through sp: it then
    leaves nothing below sp, and needs no scrub."""
    for w in words:
        op = w >> 26
        if op == 3 or (op == 0 and w & 0x3F == 9):          # jal, jalr
            return False
        if op in STORES and (w >> 21) & 31 == 29:
            return False
    return True


def leaves_no_stack(orig, swap, new, old):
    """Both the original (to its last return) and the new code (to the next
    `jr ra` and its delay slot, or what follows if the compiler put it
    elsewhere: then it is scrubbed) are frameless."""
    def body(e, start, limit):
        out = []
        for a in range(start, limit, 4):
            out.append(e.r32(a))
            if len(out) >= 2 and out[-2] == JR_RA:
                return out, True
        return out, False
    ow, ok1 = body(orig, old, old + 0x4000)
    nw, ok2 = body(swap, new, new + 0x4000)
    if not (ok1 and ok2):
        return False
    # a branch past the first return means more code: scrub to be safe
    return frameless(ow) and frameless(nw) and not any(branch_past(w, k, len(ow)) for k, w in enumerate(ow)) \
        and not any(branch_past(w, k, len(nw)) for k, w in enumerate(nw))


def branch_past(w, k, n):
    """Whether instruction k (of n) branches or jumps beyond the n words."""
    op = w >> 26
    if op == 2:                                   # j (a tail call): leaves nothing of its own, but the callee may
        return True
    if op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op in (16, 17, 18) and (w >> 21) & 31 == 8):
        off = w & 0xFFFF
        off = off - 0x10000 if off & 0x8000 else off
        return not (0 <= k + 1 + off < n)
    return False


def clear_dead_stack(m):
    sp = m.r[29] & 0xFFFFFFFF
    m.mem[sp - DEAD_STACK:sp] = bytes(DEAD_STACK)


def replay(job):
    """One case: the two machines side by side for `updates` updates. The
    coverage kept is that of the updates compared."""
    case, updates, code, table, cover = job
    t0 = time.time()
    symbols = Symbols()
    ram, vu_r = case_start(case)
    orig, swap = machine(ram, vu_r), machine(ram, vu_r)
    for addr, word in case.get("mem", {}).items():   # a synthetic case's words
        orig.w32(addr, word)
        swap.w32(addr, word)
    recorded = run_input(case["run"]) if case.get("run") else None
    pressed = case_input(orig, case, recorded), case_input(swap, case, recorded)
    for addr, data in code:
        swap.mem[addr:addr + len(data)] = data
    patches = []
    for new, old in table.values():
        patches.append((old, bytes(swap.mem[old:old + 8])))
        swap.w32(old, J | (new >> 2) & 0x03FFFFFF)
        swap.w32(old + 4, NOP)
    jumps = [(old, bytes(swap.mem[old:old + 8])) for old, _ in patches]
    scrubbed = [(new, old) for new, old in table.values() if not leaves_no_stack(orig, swap, new, old)]
    if PY_SCRUB:
        for e in (orig, swap):
            for addr in GARBAGE_READERS:
                e.watch[addr] = clear_dead_stack
        StackScrub(orig, [old for _, old in scrubbed])
        StackScrub(swap, [new for new, _ in scrubbed])   # the old entry jumps there; new code calls it directly
    else:   # the same, inside the machine (r5900.R5900.scrub)
        orig.scrub([old for _, old in scrubbed], GARBAGE_READERS, DEAD_STACK, STACK_WINDOW)
        swap.scrub([new for new, _ in scrubbed], GARBAGE_READERS, DEAD_STACK, STACK_WINDOW)
    orig.cover(*cover)
    a = np.frombuffer(orig.mem, np.uint8, count=PS2_RAM)
    b = np.frombuffer(swap.mem, np.uint8, count=PS2_RAM)
    mode0 = orig.r32(MODE)
    result = {"state": case["name"], "status": "same", "detail": [], "updates": 0}
    alike = set()
    olds = [(old, symbols.end(old)) for _, old in table.values()]
    back = {new: old for new, old in table.values()}
    if DRAW:
        masks = olds + [(CODE_AT, CODE_END), STACK_WINDOW]
        for e in (orig, swap):
            struct.pack_into(f"<I{2 * len(masks)}I", e.mem, DMA_MASK_AT, len(masks), *(v for m in masks for v in m))
    marks = bytes(orig.marks)
    # The two machines share nothing, and ctypes lets go of Python's lock while the machine runs: the swapped one's
    # update runs in a second thread beside the original's (2026-11-09; half the time of a replay with cores free).
    side = ThreadPoolExecutor(1)
    for n in range(updates):
        ahead = side.submit(update, swap, case, pressed[1])
        so = update(orig, case, pressed[0])
        ss = ahead.result()
        if so:
            result.update(status="stopped", detail=[f"the original stopped in update {n}: {so}"])
            break
        if ss:
            result.update(status="differs", differs_at=n, detail=[f"update {n}: the swapped machine stopped: {ss}"])
            break
        result["updates"] = n + 1
        for old, data in patches:
            swap.mem[old:old + 8] = data
        same, left = compare(orig, swap, a, b, n, updates), None
        if not same:
            left = return_addresses_alike(orig, swap, np.flatnonzero(a != b), olds, back, alike)
            same = not len(left)
        detail = [] if same else describe(orig, swap, symbols, idx=left)
        if DRAW and orig.mem[SPR_AT:SPR_AT + SPR_SIZE] != swap.mem[SPR_AT:SPR_AT + SPR_SIZE]:
            detail += describe_spr(orig, swap)
        if DRAW and orig.mem[DMA_LOG_AT:DMA_LOG_AT + 16] != swap.mem[DMA_LOG_AT:DMA_LOG_AT + 16]:
            ho, no = struct.unpack_from("<QQ", orig.mem, DMA_LOG_AT)
            hs, ns = struct.unpack_from("<QQ", swap.mem, DMA_LOG_AT)
            detail.append(f"the DMA sent other data this update: original {no} transfers (hash {ho:#018x}), "
                          f"swapped {ns} (hash {hs:#018x})")
            first = first_dma_difference(orig, swap, no)
            if first:
                detail.append(first)
        for old, data in jumps:
            swap.mem[old:old + 8] = data
        v0o, v0s = orig.r[2], swap.r[2]
        if case.get("v0", True) and v0o != v0s:
            detail.insert(0, f"v0: original {v0o:#x}, swapped {v0s:#x}")
        if orig.vu_r != swap.vu_r:
            detail.insert(0, f"VU0's random register: original {orig.vu_r:#x}, swapped {swap.vu_r:#x}")
        if detail:
            result.update(status="differs", differs_at=n, detail=[f"update {n} differs:"] + detail)
            break
        marks = bytes(orig.marks)
        if paused(orig, mode0, pressed[0]):
            result["detail"] = [f"the game paused in update {n}: the replay ends there"]
            break
        for e, p in zip((orig, swap), pressed):
            if p:
                p.follow(e)
    if alike:
        result["detail"].append(f"{len(alike)} word(s) holding a return address into a checked function "
                                "or a stack address counted the same (see return_addresses_alike): "
                                + ", ".join(f"{w:#x}" for w in sorted(alike)[:8]))
    side.shutdown()
    result["marks"] = marks
    result["seconds"] = round(time.time() - t0, 1)
    return result


def call_target(m, ra, back):
    """What the call just before return address RA calls: its jal's target
    (BACK: {new code address: the original's}, so a call to new code names
    the function it replaces), "jalr", or None when RA is not after a call."""
    if ra & 3 or not (0x100000 <= ra < PS2_RAM or CODE_AT <= ra < CODE_END):
        return None
    w = m.r32(ra - 8)
    if w >> 26 == 3:   # jal
        t = ((ra - 8) & 0xF0000000) | (w & 0x03FFFFFF) << 2
        return back.get(t, t)
    if w >> 26 == 0 and w & 0x3F == 9:   # jalr
        return "jalr"
    return None


def return_addresses_alike(orig, swap, idx, olds, back, alike):
    """The differing bytes IDX less the words that hold, on the original, a
    return address inside one of the swapped functions and, on the swapped
    machine, a return address in the new code after a call to the same
    function (or both after a jalr). The game sometimes copies a saved ra
    into data: actor_init copies 256 bytes from a template on the caller's
    stack, past its end into the frame's saved registers (verified,
    weapon_eject_shell's shell actor, +0x208), and no rewrite can make a
    return address into new code equal the original's. The words so counted
    are added to ALIKE, which the case's result reports. OLDS: the swapped
    originals' [start, end) spans; BACK: {new entry: original entry}.

    Likewise a word holding a stack address on both machines (both in
    STACK_WINDOW): library code saves sp (sceOpen), actor_init copies a
    caller's stack into a new actor, and the address then differs by the
    difference of the two frames' sizes (verified, 2026-11-07: 0x51e704
    holds 0x021efbe0 and 0x021efb40, 0xa0 apart, the frames of
    script_run_actions). Only the pointer is excused: what the game reads
    through it is compared as before."""
    keep = []
    lo_stack, hi_stack = STACK_WINDOW
    for w in sorted({i & ~3 for i in idx.tolist()}):
        o, s = orig.r32(w), swap.r32(w)
        if lo_stack <= o < hi_stack and lo_stack <= s < hi_stack:
            alike.add(w)
        elif (CODE_AT <= s < CODE_END and any(lo <= o < hi for lo, hi in olds)
                and call_target(orig, o, back) is not None
                and call_target(orig, o, back) == call_target(swap, s, back)):
            alike.add(w)
        else:
            keep.append(w)
    keep = set(keep)
    return np.array([i for i in idx.tolist() if i & ~3 in keep], dtype=np.int64)


def compare(orig, swap, a, b, n, updates):
    """Whether the two machines' RAM (the first 32 MB) is the same after
    update `n`: a memcmp in the interpreter's library (numpy's array_equal
    made a 32 MB array of booleans each time, a third of a replay's time).
    A compare of only the pages the code wrote missed what Python's stubs
    write (the vblank count, the sound sync flag), so it is all of it."""
    if PY_SCRUB:
        return np.array_equal(a, b)   # the old way, for comparing
    return orig.same_memory(swap, PS2_RAM)


# ---- coverage

def conditional(w):
    """Whether the instruction word is a branch that can go either way."""
    op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
    if op in (4, 5, 20, 21):                  # BEQ BNE BEQL BNEL
        return rs != rt
    if op in (6, 7, 22, 23):                  # BLEZ BGTZ and their likely forms
        return rs != 0
    if op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19):   # REGIMM: BLTZ BGEZ ... BGEZALL
        return rs != 0
    if op in (16, 17, 18) and rs == 8:        # BC0 BC1 BC2
        return True
    return False


def spans(offsets):
    out = []
    for o in offsets:
        if out and o == out[-1][1] + 4:
            out[-1][1] = o
        else:
            out.append([o, o])
    return ", ".join(f"+{a:#x}" if a == b else f"+{a:#x}-+{b:#x}" for a, b in out)


def elf_words(start, end):
    """The executable's instruction words from `start` to `end`."""
    elf = slurp(ELF, True)
    phoff, = struct.unpack_from("<I", elf, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", elf, 0x2A)
    for k in range(phnum):
        p_type, off, vaddr, _, filesz, _, _, _ = struct.unpack_from("<8I", elf, phoff + k * phentsize)
        if p_type == 1 and vaddr <= start and end <= vaddr + filesz:
            return list(struct.unpack_from(f"<{(end - start) // 4}I", elf, off + start - vaddr))
    raise ValueError(f"{start:#x}-{end:#x} not in the executable")


JR_RA = 0x03E00008


def coverage(marks, lo, start, end, words):
    """A function's coverage from the merged marks (`cover` from `lo`).
    Words after its last `jr ra` and delay slot (padding, or code Ghidra
    gave the wrong function) are counted apart, in `tail`."""
    last = max((k for k, w in enumerate(words) if w == JR_RA), default=len(words) - 2)
    end_body = start + 4 * min(len(words), last + 2)
    ran, never, one_way, both, branches = 0, [], [], 0, 0
    tail = [addr - start for addr in range(end_body, end, 4)]
    for k, addr in enumerate(range(start, end_body, 4)):
        m = marks[(addr - lo) // 4]
        if m & r5900.RAN:
            ran += 1
        else:
            never.append(addr - start)
        if conditional(words[k]):
            branches += 1
            taken, on = m & r5900.BRANCHED, m & r5900.WENT_ON
            if taken and on:
                both += 1
            elif taken or on:
                one_way.append((addr - start, "only taken" if taken else "only fell through"))
    return {"instructions": (end_body - start) // 4, "ran": ran, "never": never, "tail": tail,
            "branches": branches, "both_ways": both, "one_way": one_way,
            "reached": bool(marks[(start - lo) // 4] & r5900.RAN)}


# ---- the check

def run_states():
    """Every playthrough snapshot, as RUN/NAME."""
    return sorted(state_name(p) for p in glob.glob(os.path.join(RUNS, "*.states", "*.p2s")))


def usable_states(runs=True):
    """The owner's savestates but the held-out ones, then (`runs`) every
    playthrough snapshot."""
    held = set(expected.load()["holdout"])
    names = sorted(os.path.basename(p)[:-4] for p in glob.glob(os.path.join(STATES, "*.p2s")))
    return [n for n in names if n not in held] + (run_states() if runs else [])


def state_name(s):
    """NAME or RUN/NAME from a name or a savestate's path."""
    s = s[:-4] if s.endswith(".p2s") else s
    parent = os.path.basename(os.path.dirname(s))
    if parent.endswith(".states"):
        return parent[:-len(".states")] + "/" + os.path.basename(s)
    if s.count("/") == 1 and not os.path.isabs(s):
        return s
    return os.path.basename(s)


def check_states(states):
    """The savestates' names (NAME or RUN/NAME, `state_path`), refusing a
    held-out one before reading it."""
    held = set(expected.load()["holdout"])
    states = [state_name(s) for s in states]
    refused = [s for s in states if s.rpartition("/")[2] in held]
    if refused:
        raise SystemExit("held-out savestates, never used: " + ", ".join(refused))
    absent = [s for s in states if not os.path.exists(state_path(s))]
    if absent:
        raise SystemExit("no such savestate: " + ", ".join(absent))
    return states


def prepared(srcs, symbols, cover=None):
    """SRCS built and linked: (table, code, files, cover), `cover` the span
    of the originals swapped, unless given."""
    with tempfile.TemporaryDirectory(suffix=".swap") as work:
        table, code, files = link(srcs, symbols, work)
    olds = sorted((old, symbols.end(old)) for _, old in table.values())
    return table, code, files, cover or (olds[0][0], olds[-1][1])


def run_batches(batches, jobs):
    """Replays each (prepared, cases, updates) of `batches`, all in one
    pool; returns each batch's results in order. `updates`: one count, or
    one per case."""
    work, counts = [], []
    for (table, code, _, cover), cases, updates in batches:
        each = updates if isinstance(updates, list) else [updates] * len(cases)
        work += [(c, u, code, table, cover) for c, u in zip(cases, each)]
        counts.append(len(cases))
    for run in {c["run"] for c in (w[0] for w in work) if c.get("run")}:
        run_input(run)   # the cache, made once before the workers read it
    with multiprocessing.get_context("fork").Pool(jobs or min(len(work), os.cpu_count() or 1)) as pool:
        results = list(pool.imap(replay, work))
    out = []
    for n in counts:
        out.append(results[:n])
        results = results[n:]
    return out


def differing(cases, results):
    return [(c, r) for c, r in zip(cases, results) if r["status"] == "differs"]


SPLIT_CASES = 3   # the differing cases a split replays: those that differed soonest


def blame(srcs, bad, symbols, jobs, say):
    """The files of a differing batch to blame: [[src], ...], a group of
    several when only they together differ. Of `bad`, [(case, the update
    it first differed in)], the SPLIT_CASES that differed soonest are
    replayed, each to its own update, halving the files each round, all
    the halves at once; the caller then replays the rest in full."""
    bad = sorted(bad, key=lambda cn: cn[1])[:SPLIT_CASES]
    culprits, pending = [], [(list(srcs), bad)]
    while pending:
        tasks = []
        for files, cs in pending:
            if len(files) == 1:
                culprits.append(files)
            else:
                half = len(files) // 2
                tasks += [(files[:half], cs), (files[half:], cs)]
        if not tasks:
            break
        say("  splitting: " + "; ".join(f"{len(p)} files over {len(cs)} cases to update {max(n for _, n in cs)}"
                                        for p, cs in tasks))
        runs = run_batches([(prepared(p, symbols), [c for c, _ in cs], [n + 1 for _, n in cs])
                            for p, cs in tasks], jobs)
        pending = []
        for k in range(0, len(tasks), 2):
            found = False
            for (part, cs), results in zip(tasks[k:k + 2], runs[k:k + 2]):
                still = [(c, r["differs_at"]) for (c, _), r in zip(cs, results) if r["status"] == "differs"]
                if still:
                    found = True
                    pending.append((part, still))
            if not found:
                culprits.append(tasks[k][0] + tasks[k + 1][0])
    return culprits


MAP = os.path.join(ROOT, "research", "coverage-map.tsv")


def map_updates(path=MAP):
    """The updates per savestate the coverage map ran (its .md says "for N updates"): `--reaching`'s default, since
    a case the map saw reach a function late (after update 300, say) is UNREACHED in a shorter replay."""
    try:
        m = re.search(r"for (\d+) updates", open(os.path.splitext(path)[0] + ".md").read())
        return int(m.group(1)) if m else 600
    except OSError:
        return 600


def reaching(names, path=MAP):
    """The cases the coverage map (`coverage_map.py`, 600 updates) saw
    reach any of `names`: replaying only them is the same check for 300
    updates or fewer, since a case that never runs a swapped function
    can't differ."""
    import csv
    out = set()
    with open(path) as f:
        for row in csv.DictReader(f, delimiter="\t"):
            if row["name"] in names and row["reached_by"]:
                out |= set(row["reached_by"].split(","))
    return sorted(out)


def check(srcs, states=None, updates=300, jobs=None, say=print, cases=None, split=True, near=False):
    """Runs the whole check of one source file or a batch (a list); returns
    the report as a dict. `cases` replaces the savestates with synthetic
    cases ({name, entry, regs}, optionally `mem` {address: word} written
    first, on the boot RAM): the checker's own tests, and inputs for
    branches the replays miss. `near`: only the cases the coverage map
    saw reach the functions (`reaching`).

    A batch is checked as one: every file swapped in at once, so the
    replays cost the same as for one file. If it differs and `split`, the
    files are halved over the cases that differed soonest until the ones
    to blame are found (`blame`), and the rest replayed again over every
    differing case in full, until they are equal there. Each file gets its own verdict in
    `files`."""
    srcs = [srcs] if isinstance(srcs, str) else list(srcs)
    symbols = Symbols()
    batch = prepared(srcs, symbols)
    table, _, files, cover = batch
    if cases is None and near:
        states = reaching(set(table)) if updates <= 600 else None
        if states == []:
            say("the coverage map has no case reaching these functions")
            states = None
    if cases is None:
        cases = [state_case(s) for s in check_states(states or usable_states())]
    olds = sorted((old, symbols.end(old), n) for n, (_, old) in table.items())

    def shown(src):
        r = os.path.relpath(src)
        return os.path.abspath(src) if r.startswith("..") else r

    say(f"swap_check {', '.join(shown(s) for s in srcs)}: " + ", ".join(
        f"{n} {old:#x} ({end - old} bytes, new at {table[n][0]:#x})" for old, end, n in olds))
    results, = run_batches([(batch, cases, updates)], jobs)
    marks = np.zeros(len(results[0]["marks"]), np.uint8)
    for r in results:
        marks |= np.frombuffer(r["marks"], np.uint8)
        say(f"  {r['state']}: {r['updates']} updates, {r['status']} ({r['seconds']} s)")
        for line in r["detail"]:
            say("      " + line)
    culprits, rest, bad = [], list(srcs), differing(cases, results)
    if bad and not split:
        culprits = [list(srcs)]
    while bad and split:
        if len(rest) == 1:
            culprits.append(rest)
            break
        found = blame(rest, [(c, r["differs_at"]) for c, r in bad], symbols, jobs, say)
        culprits += found
        blamed = {s for group in found for s in group}
        rest = [s for s in rest if s not in blamed]
        if not rest:
            break
        say(f"  the other {len(rest)} files, over the {len(bad)} cases that differed, in full:")
        again, = run_batches([(prepared(rest, symbols, cover), [c for c, _ in bad], updates)], jobs)
        for r in again:
            marks |= np.frombuffer(r["marks"], np.uint8)
            say(f"    {r['state']}: {r['updates']} updates, {r['status']} ({r['seconds']} s)")
            for line in r["detail"]:
                say("        " + line)
        bad = differing([c for c, _ in bad], again)
    for group in culprits:
        say("  to blame: " + (shown(group[0]) if len(group) == 1 else
                              "only together: " + ", ".join(shown(s) for s in group)))
    funcs = {}
    for old, end, n in olds:
        words = elf_words(old, end)
        c = coverage(marks, cover[0], old, end, words)
        funcs[n] = c
        say(f"  {n}: " + (f"{c['ran']} of {c['instructions']} instructions ran; branches: "
                          f"{c['both_ways']} of {c['branches']} both ways"
                          if c["reached"] else "never reached by these replays"))
        if c["reached"] and c["never"]:
            say(f"      never ran: {spans(c['never'])}")
        for off, how in c["one_way"]:
            say(f"      branch +{off:#x}: {how}")
        if c["tail"]:
            say(f"      after its last return, not counted: {spans(c['tail'])}")
    blamed = {s for group in culprits for s in group}
    verdicts = {}
    for src in srcs:
        fs = [funcs[n] for n in files[src]]
        verdicts[src] = ("DIFFERS" if src in blamed else "SAME" if all(c["reached"] for c in fs)
                         else "UNREACHED")
        partial = verdicts[src] == "SAME" and any(c["never"] or c["one_way"] for c in fs)
        if len(srcs) > 1:
            say(f"  {shown(src)}: {verdicts[src]}" + (" (on the paths reached)" if partial else ""))
    vs = set(verdicts.values())
    verdict = "DIFFERS" if "DIFFERS" in vs else "SAME" if vs == {"SAME"} else "UNREACHED"
    say(f"verdict: {verdict}" + ("" if verdict != "SAME" or all(
        not c["never"] and not c["one_way"] for c in funcs.values()) else " (on the paths the replays reached)"))
    return {"verdict": verdict, "functions": funcs, "files": verdicts, "culprits": culprits,
            "states": [{k: v for k, v in r.items() if k != "marks"} for r in results]}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("src", nargs="+", help="one source file, or several checked as one batch")
    ap.add_argument("--state", action="append",
                    help="a savestate: NAME, RUN/NAME or a path (repeat); default: every usable one")
    ap.add_argument("--updates", type=int,
                    help="updates per savestate (default 300; with --reaching, the coverage map's count, 600)")
    ap.add_argument("--jobs", type=int)
    ap.add_argument("--json", help="also write the report here")
    ap.add_argument("--reaching", action="store_true",
                    help="only the cases the coverage map saw reach these functions (the same verdict, faster)")
    ap.add_argument("--no-split", action="store_true",
                    help="on DIFFERS, don't search the batch for the files to blame")
    a = ap.parse_args()
    if a.updates is None:
        a.updates = map_updates() if a.reaching and not a.state else 300
    report = check(a.src, a.state, a.updates, a.jobs, split=not a.no_split, near=a.reaching and not a.state)
    if a.json:
        with open(a.json, "w") as f:
            json.dump(report, f, indent=1)
    sys.exit({"SAME": 0, "DIFFERS": 1}.get(report["verdict"], 2))


if __name__ == "__main__":
    main()
