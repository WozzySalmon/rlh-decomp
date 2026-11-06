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
import sys

from paths import REPO, ELF

sys.path.insert(0, os.path.join(REPO, "scripts", "r5900"))
sys.path.insert(0, os.path.join(REPO, "scripts"))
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
PAD_READ = 0x1AB9C8 + 0x114      # pad_update_ports, just after scePadRead returns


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
    length it was given), and writes nothing."""
    e.vu_r = vu_r
    e.stubs[DEBUG_WRITE] = lambda m: m.s(2, m.r[5] & 0xFFFFFFFF)
    return e


class Input:
    """The player's controller input, from a trace's rows (`pad`, the port's
    rlh_trace.py since 2026-11-06), pressed again in a replay: after the
    game's scePadRead fills its buffer from the savestate's stale pad data,
    the bytes the PS2 read for that update replace them. An update the
    trace missed keeps the last bytes. Call `next` before each update: the
    replay doesn't run frame_draw_world, which counts updates on the PS2.
    Checked against PCSX2 (c0d06a-19, walking): 1 transient row of 70 off,
    against Nick drifting from update 34 without it."""
    def __init__(self, e, rows):
        self.pads = {r["u"]: bytes.fromhex(r["pad"]) for r in rows if "pad" in r}
        self.u, self.last = e.r32(UPDATES), None
        e.watch[PAD_READ] = self.feed

    def __bool__(self):
        return bool(self.pads)

    def next(self):
        self.u += 1
        self.last = self.pads.get(self.u, self.last)

    def feed(self, m):
        if m.r[22] == 0 and self.last is not None:    # s6: the port, controller 1 only
            m.mem[PAD:PAD + PAD_BYTES] = self.last


def machine(state):
    """The interpreter holding a savestate's RAM (no boot: the RAM has it)."""
    e = r5900.R5900(ELF, boot=False)
    e.mem[:PS2_RAM] = ps2_reference.read_entry(state, "eeMemory.bin")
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
    pressed = Input(e, listed)
    if pressed:
        print("pressing the trace's recorded input")
    mem = Mem(e)
    compared = differ = 0
    for n in range(count):
        pressed.next()
        update(e)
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
