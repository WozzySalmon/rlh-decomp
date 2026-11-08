"""replay_trace.py STATE.p2s TRACE.jsonl [UPDATES]: the original's own update
replayed from a savestate in the port's R5900 interpreter, against the PS2's
trace of the same stretch.

Each update calls the game's level update (`level_change` 0x1adc70) on the
savestate's RAM and compares every traced actor's position, clip and frame
with the PS2 trace's row of the same state tick. The proof that the
interpreter is the PS2 for game code (2026-11-06: from the owner's C1D02A
robot-lure state, all 1,800 updates, all 79 actors, equal; 26 s).

When the trace's rows carry the controller input (`pad`), the replay
presses it (`Input`); without it, the savestate's last pad reading stays.

RAM is grown past the PS2's 32 MB so the interpreter's stack (and later the
swapped-in code) sit outside the game's memory. Never pass a held-out
savestate (the port's scripts/expected.toml, [holdout]).
"""
import json
import os
import struct
import sys

from paths import REPO, ELF

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "r5900"))   # this repo's copy of the port's interpreter
sys.path.insert(0, os.path.join(REPO, "scripts"))
import disc  # noqa: E402
import r5900  # noqa: E402
import ps2_reference  # noqa: E402
import rlh_trace  # noqa: E402

PS2_RAM = 0x02000000
r5900.RAM = 0x02200000           # the PS2's 32 MB, then room for the stack and new code
r5900.STACK_TOP = 0x021F0000
LEVEL_UPDATE = 0x1ADC70          # level_change: one update of the level
TICK = 0x410490                  # the state tick (rlh_state.TICK)
DEBUG_WRITE = 0x296BE0           # deci2_tty_write: the debug console, under printf
UPDATES = 0x410454               # the update counter (frame_draw_world adds one after each update)
PAD, PAD_BYTES = 0x350518, 20    # scePadRead's buffer for controller 1 (rlh_trace.PAD)
SCE_PAD_READ = 0x280A10          # scePadRead(port, slot, buffer): the feed goes where it returns
WAIT_VBLANK = 0x15C210           # wait_vblank: spins until the vblank interrupt moves VBLANKS
VBLANKS = 0x41066C               # the vblank count (the interrupt handler's; inferred)
MODE = 0x41045C                  # the front-end mode: 0 play, 2 a menu is up (the update count then waits)
SCREEN_COUNT, SCREENS = 0x40FC7C, 0x41DFE0   # the screen stack (rlh_state)
VBLANK_SEEN = 0x416F70 - 0x7430  # where wait_vblank keeps the count it started from
WAIT_SOUND = 0x15E838            # sound_wait_for_sync_flag: spins until SOUND_SYNC is set
SOUND_SYNC = 0x416F70 - 0x7434   # set by sound_iop_report_handler when the IOP reports back
CD_SEARCH_FILE = 0x1F77F0        # sceCdSearchFile(file, name): the IOP looks a file up on the disc
STREAM_OPEN = 0x160CD8           # sound_stream_open(sector, count, buffer): only stream_read_range_start's (verified: its one caller)
STREAM_WAIT = 0x160E20           # sound_stream_wait(channel): only stream_read_range_wait's (verified: its one caller)
STREAM_DONE = 0x3BCB30           # set by the read's end callback 0x1d9370 (verified: its one store)


CODE = (0x100000, 0x29C1AC)      # game code to 0x1eb748, then the libraries
# Code PCSX2 changed in the savestates' RAM (verified 2026-11-08, every word
# of CODE against the ELF). The widescreen patch (EnableWideScreenPatches:
# patches.zip SLUS-20037_F802A575.pnach, "Widescreen 16:9") rewrites five
# words of camera_setup, ui_camera_begin and camera_set_view_window; the
# owner had it on for every playthrough snapshot and 7 of the 32 usable
# savestates.
# It is not the game's code, so the ELF's words are put back. Kept: the
# GameDB patch PCSX2 always applies (GameIndex.yaml: "Swapping a COP2 op
# into place to make the flags work without delays"), two swapped pairs in
# anim_compressed_key_add and anim_compressed_key_interpolate; the
# interpreter has no COP2 delays either, so the swapped order gives the
# PS2's result there (inferred), and every savestate has it.
GAMEDB_PATCHED = (0x1D249C, 0x1D24AC, 0x1D268C, 0x1D269C)
_elf_code = None


def state_ram(path):
    """A savestate's EE RAM with the game's code as the disc has it
    (the widescreen patch undone; the GameDB patch kept)."""
    global _elf_code
    if _elf_code is None:
        _elf_code = bytes(r5900.R5900(ELF, boot=False).mem[CODE[0]:CODE[1]])
    ram = bytearray(ps2_reference.read_entry(path, "eeMemory.bin"))
    for a in range(CODE[0], CODE[1], 4):
        if a in GAMEDB_PATCHED:
            continue
        o = a - CODE[0]
        if ram[a:a + 4] != _elf_code[o:o + 4]:
            ram[a:a + 4] = _elf_code[o:o + 4]
    return bytes(ram)


class Mem:
    """The interpreter's RAM as rlh_trace's readers want it."""
    def __init__(self, e): self.e = e
    def read32(self, a): return self.e.r32(a)
    def read32_many(self, xs): return [self.e.r32(a) for a in xs]
    def read_bytes(self, a, n): return bytes(self.e.mem[a & 0x1FFFFFFF:(a & 0x1FFFFFFF) + n])


def prepare(e, vu_r):
    """What a replay needs beyond the RAM: VU0's random register R (the
    savestate's, `ps2_reference.vu0_random`), and the debug console made a
    sink. The game's printf (from RenderWare's frame code, for one) ends in
    `deci2_tty_write`, which waits for the IOP to take the text and so never
    returns in the interpreter; the stub returns the byte count, as the
    original's does when the write goes through (inferred: it returns the
    length it was given), and writes nothing. `wait_vblank` (pausing the
    game calls it, through sound_pause_except_ambience) waits for an
    interrupt the interpreter has none of; its stub is one vblank passing.
    `sound_wait_for_sync_flag` (pausing, resuming, sound_sync) waits for the
    IOP's sound report, which never comes; its stub sets the flag as the
    report's handler does, without the handler's voice bookkeeping (which
    no replay has: the IOP never reports).
    """
    e.vu_r = vu_r
    e.stubs[DEBUG_WRITE] = lambda m: m.s(2, m.r[5] & 0xFFFFFFFF)
    e.stubs[WAIT_VBLANK] = vblank
    e.stubs[WAIT_SOUND] = lambda m: m.w32(SOUND_SYNC, 1)
    streams(e)
    return e


_DISC = []


def streams(e):
    """The disc reads the game streams world sections with
    (stream_read_range_start), served from the disc image (`disc`; nothing
    when there is none): the IOP finds the file and the sectors arrive in
    the stream buffer at once, as if the read had finished before the next
    instruction. `sceCdSearchFile` fills the file record (its first sector,
    size, name and date: verified against the records two savestates hold) and returns 1, or 0
    for no such file. `sound_stream_open` copies the sectors, sets the flag
    the read's end callback sets and returns stream channel 1 (what the IOP
    would pick is open; the stream channels' own records are left alone).
    `sound_stream_wait` returns at once."""
    if not _DISC:
        path = disc.iso_path()
        _DISC.append(disc.Disc(path) if path else None)
    d = _DISC[0]
    if d is None:
        return

    def search(m):
        name = bytes(m.mem[m.r[5] & 0x1FFFFFFF:(m.r[5] & 0x1FFFFFFF) + 128]).split(b"\0")[0].decode("latin-1")
        r = d.find(name)
        if r is None:
            m.s(2, 0)
            return
        at = m.r[4] & 0xFFFFFFFF
        y, mo, day, h, mi, sec = r["date"][:6]
        year = 1900 + y
        rec = (struct.pack("<II", r["lsn"], r["size"]) + r["name"].encode("latin-1")[:15].ljust(16, b"\0")
               + bytes([0, sec, mi, h, day, mo, year & 0xFF, year >> 8]))
        for k in range(0, len(rec), 4):
            m.w32(at + k, int.from_bytes(rec[k:k + 4], "little"))
        m.s(2, 1)

    def stream_open(m):
        sector, count, buf = m.r[4] & 0xFFFFFFFF, m.r[5] & 0xFFFFFFFF, m.r[6] & 0x1FFFFFFF
        data = d.sectors(sector, count)[:max(0, PS2_RAM - buf)]
        m.mem[buf:buf + len(data)] = data
        m.w32(STREAM_DONE, 1)
        m.s(2, 1)

    e.stubs[CD_SEARCH_FILE] = search
    e.stubs[STREAM_OPEN] = stream_open
    e.stubs[STREAM_WAIT] = lambda m: m.s(2, 0)


def vblank(m):
    count = m.r32(VBLANKS)
    m.w32(VBLANK_SEEN, count)
    m.w32(VBLANKS, count + 1)


class Input:
    """The player's controller input, from a trace's rows (`pad`, the port's
    rlh_trace.py since 2026-11-06), pressed again in a replay: after the
    game's scePadRead fills its buffer from the savestate's stale pad data,
    the bytes the PS2 read for that update replace them. An update the
    trace missed keeps the last bytes. Call `next` before each update: the
    replay doesn't run frame_draw_world, which counts updates on the PS2.
    Checked against PCSX2 (c0d06a-19, walking): 1 transient row of 70 off,
    against Nick drifting from update 34 without it. `pads`: {update: the
    20 bytes as hex}, `pads_of` a trace's rows.

    Menus (`follow`, with `menus`: {update: the screen stack} for the rows
    whose stack holds more than the game's screen 0): frame_draw_world
    counts an update only while the front-end mode is 0 (verified,
    0x1ad974), so while a receipt or a message box is up the PS2 runs the
    level update frame after frame with no trace row, and the input that
    closed it is never recorded. Nor can a replay close one itself: the
    tint fade that ends the close runs in the draw pass. So where the
    replay's update leaves a menu up and the trace's next row is back in
    play, `follow` closes it as the PS2 did: the mode to 0 and the screen
    stack to the trace's. What closing does besides (sounds, the tint, a
    yes/no answer) is not replayed."""
    def __init__(self, e, pads, menus=None):
        self.pads = {u: bytes.fromhex(h) for u, h in pads.items()}
        self.menus = menus or {}
        self.u, self.last = e.r32(UPDATES), None
        e.watch[SCE_PAD_READ] = self.read

    def __bool__(self):
        return bool(self.pads)

    def next(self):
        self.u += 1
        self.last = self.pads.get(self.u, self.last)

    def read(self, m):
        """On entry to scePadRead for port 0 (controller 1 only), the feed is
        set on its return address, so it follows a pad_update_ports swapped
        in by swap_check as well as the original's (verified: the original's
        return is 0x1ABADC, where the feed used to be fixed)."""
        if m.r[4] & 0xFFFFFFFF:
            return
        ra = m.r[31] & 0xFFFFFFFF
        prior = m.watch.get(ra)
        def returned(mm):
            if prior:
                mm.watch[ra] = prior
            else:
                del mm.watch[ra]
            if self.last is not None:
                mm.mem[PAD:PAD + PAD_BYTES] = self.last
            if prior:
                prior(mm)
        m.watch[ra] = returned

    def follow(self, m):
        """After an update: closes a menu the PS2 had closed by the next
        row (see the class). True when it did."""
        u = self.u + 1
        if m.r32(MODE) != 2 or u not in self.pads or u in self.menus:
            return False
        m.w32(MODE, 0)
        m.mem[SCREEN_COUNT] = 1
        m.w32(SCREENS, 0)
        return True


def pads_of(rows):
    """{update: pad hex} from trace rows that carry it."""
    return {r["u"]: r["pad"] for r in rows if "pad" in r}


def menus_of(rows):
    """{update: screen stack} from the trace rows with a menu up."""
    return {r["u"]: r["screens"] for r in rows if r.get("screens", [0]) != [0]}


def machine(state):
    """The interpreter holding a savestate's RAM (no boot: the RAM has it)."""
    e = r5900.R5900(ELF, boot=False)
    e.mem[:PS2_RAM] = state_ram(state)
    return prepare(e, ps2_reference.vu0_random(state))


def update(e):
    e.reset()
    e.call(LEVEL_UPDATE, max_steps=50_000_000)


def differences(port, ps2):
    """Traced actors whose position, clip or frame differ."""
    key = lambda a: (a["id"], a["kind"], a.get("model"))  # noqa: E731
    mine = {key(a): a for a in port["actors"]}
    out = []
    for k, q in ((key(a), a) for a in ps2["actors"]):
        p = mine.get(k)
        if p is None:
            out.append(f"{k} missing")
            continue
        apart = max(abs(x - y) for x, y in zip(p["pos"], q["pos"]))
        if apart > 1e-3 or p["clip"] != q["clip"] or p["frame"] != q["frame"]:
            out.append(f"{k}: apart {apart:.4f}, clip {p['clip']}/{q['clip']}, frame {p['frame']}/{q['frame']}")
    return out


def main():
    state, trace = sys.argv[1], sys.argv[2]
    with open(trace) as f:
        listed = [json.loads(line) for line in f]
    rows = {r["tick"]: r for r in listed}
    count = int(sys.argv[3]) if len(sys.argv) > 3 else len(rows)
    e = machine(state)
    pressed = Input(e, pads_of(listed), menus_of(listed))
    if pressed:
        print("pressing the trace's recorded input")
    mem = Mem(e)
    compared = differ = 0
    for n in range(count):
        pressed.next()
        update(e)
        pressed.follow(e)
        ps2 = rows.get(e.r32(TICK))
        if ps2 is None:
            continue   # the PS2 tracer skips a row now and then
        _, row = rlh_trace.read_row(mem, None)
        bad = differences(row, ps2)
        compared += 1
        if bad:
            differ += 1
            print(f"update {n} (tick {ps2['tick']}): {len(bad)} of {len(ps2['actors'])} differ: {bad[:4]}")
    print(f"{compared} updates compared, {differ} with differences")
    sys.exit(1 if differ else 0)


if __name__ == "__main__":
    main()
