"""replay_trace.py STATE.p2s TRACE.jsonl [UPDATES]: the original's own update
replayed from a savestate in the port's R5900 interpreter, against the PS2's
trace of the same stretch.

Each update calls the game's level update (`level_change` 0x1adc70) on the
savestate's RAM and compares every traced actor's position, clip and frame
with the PS2 trace's row of the same state tick. The proof that the
interpreter is the PS2 for game code (2026-11-06: from the owner's C1D02A
robot-lure state, all 1,800 updates, all 79 actors, equal; 26 s).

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
    rows = {r["tick"]: r for r in map(json.loads, open(trace))}
    count = int(sys.argv[3]) if len(sys.argv) > 3 else len(rows)
    e = machine(state)
    mem = Mem(e)
    compared = differ = 0
    for n in range(count):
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
