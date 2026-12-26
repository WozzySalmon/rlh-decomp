"""run_game.py [--elf FILE] [--seconds N] [--shots DIR] [--iso ISO]: boots the built game in PCSX2 and plays it from
power-on into its first level.

Starts PCSX2 on a private display with FILE (default build/game/SLUS_200.37, scripts/build_game.py's; `--ours` makes
SLUS_200.37.ours) in place of the disc's own executable, with the disc for everything else (ISO, or RLH_ISO, or the .iso
beside RLH_DATA). It presses through the movies and menus into a new game, walks about for N seconds (default 12) and
writes a screenshot at each stage into DIR (default build/game/shots). No savestate is loaded: one would bring the
original's code back with it. The emulator runs at up to 3 times the speed; a run takes about a minute and a half.

Uses the port's emulator helper (its scripts/ps2_session.py) and a copy of its play profile; nothing of either is changed.
Exit 0 when Nick was in the first level and moved, the game's updates still ran at the end, and the code in the
emulator's memory was FILE's all along.
"""
import argparse
import glob
import math
import os
import subprocess
import sys
import tempfile
import time

from paths import ELF, REPO

os.environ.setdefault("PCSX2_QT", "/root/tools/pcsx2-current/squashfs-root/usr/bin/pcsx2-qt")
sys.path.insert(0, os.path.join(REPO, "scripts"))
import ps2_session as ps  # noqa: E402
import rlh_state  # noqa: E402
import rlh_trace  # noqa: E402
from pcsx2_pine import Pine  # noqa: E402

PROFILE = os.environ.get("RLH_PCSX2_PROFILE") or os.path.expanduser("~/.local/share/rlh-play")
FIRST_LEVEL, MAIN_MENU = 13, 33             # the prologue's opening level; the title screen's menu
CODE = (0x100000, 0x29C1AC)                  # what is compared with the file: all the code, the libraries' too


class Boot(ps.Session):
    """ps2_session's PCSX2, started from power-on with another executable in place of the disc's."""

    def __init__(self, elf, iso, speed=3):
        super().__init__(None, upscale=1)
        self.elf, self.iso, self.speed = os.path.abspath(elf), iso, speed

    def start(self):
        self.lock = ps.hold_lock(wait=60)
        work = tempfile.mkdtemp(prefix="rlh-boot-")
        self.dirs.append(work)
        data = os.path.join(work, "profile")
        rlh_trace.copy_profile(PROFILE, data, ps.SLOT, {"Renderer": "12", "upscale_multiplier": str(self.upscale),
                                                        "EnableFastBoot": "true",
                                                        "NominalScalar": str(self.speed)})
        read, write = os.pipe()
        self.xvfb = subprocess.Popen(["Xvfb", "-displayfd", str(write), "-screen", "0", "%dx%dx24" % ps.SIZE],
                                     pass_fds=[write], stderr=subprocess.DEVNULL)
        os.close(write)
        with os.fdopen(read) as f:
            display = ":" + f.readline().strip()
        self.env.update(DISPLAY=display, XDG_RUNTIME_DIR=os.environ.get("XDG_RUNTIME_DIR", "/run/user/0"))
        os.makedirs(self.env["XDG_RUNTIME_DIR"], exist_ok=True)
        os.environ["DISPLAY"] = display
        self.log = os.path.join(work, "pcsx2.log")
        with open(self.log, "w") as log:
            self.emulator = subprocess.Popen([ps.QT, "-batch", "-datapath", data, "-elf", self.elf, self.iso],
                                             env=self.env, stdout=log, stderr=subprocess.STDOUT)
        self.pine = Pine(path=os.path.join(self.env["XDG_RUNTIME_DIR"], f"pcsx2.sock.{ps.SLOT}"))
        self.snaps = os.path.join(data, "PCSX2", "snaps")
        self.until(self.running, 60, "PCSX2 did not start the game")
        self.window = self.xdo("search", "--name", "pcsx2-qt|Run Like Hell|SLUS", check=False).split()[-1]
        self.xdo("windowfocus", self.window, check=False)

    def running(self):
        """Whether the file's code is in memory."""
        try:
            return self.pine.read32(CODE[0] + 8) == self.word(CODE[0] + 8)
        except (OSError, RuntimeError):
            self.pine.close()
            return False

    def until(self, test, seconds, why):
        end = time.time() + seconds
        while not test():
            if self.emulator.poll() is not None or time.time() > end:
                with open(self.log) as f:
                    raise SystemExit(f"{why}:\n" + "".join(f.readlines()[-15:]))
            time.sleep(0.2)

    def word(self, addr):
        with open(self.elf, "rb") as f:
            f.seek(addr - 0x100000 + 0x1000)
            return int.from_bytes(f.read(4), "little")

    def code_differs(self):
        """How many words of the code in memory aren't the file's."""
        with open(self.elf, "rb") as f:
            f.seek(0x1000)
            ours = f.read(CODE[1] - CODE[0])
        live = self.pine.read_bytes(CODE[0], CODE[1] - CODE[0])
        return sum(ours[i:i + 4] != live[i:i + 4] for i in range(0, len(ours), 4))


def play(s, shots, seconds):
    """From power-on into the first level and about; returns what went wrong, or None."""
    def shot(name):
        s.shot(os.path.join(shots, name + ".png"))
        print(f"{name}: update {s.counter()}, level {s.state_now()['level']['name'] or s.state_now()['level']['record']}")

    seen, end, n = set(), time.time() + 100, 0
    while True:
        now = s.state_now()
        screens, level = now["screens"], now["level"]["record"]
        if level == FIRST_LEVEL and now["player"] and screens == [0]:
            break                                    # in the level, nothing open over it
        if time.time() > end:
            return f"no level after 100 s (level {level}, screens {screens})"
        for name, there in (("menu", MAIN_MENU in screens), ("loading", level == FIRST_LEVEL and not now["player"])):
            if there and name not in seen:
                seen.add(name)
                shot(name)
        s.tap(ps.CROSS if n % 3 or MAIN_MENU in screens else ps.START, 0.08)     # Start skips a movie
        n += 1
        time.sleep(0.5)
    ran, end = 0, time.time() + 40                    # the opening movie: updates stand still until it ends or is skipped
    while ran < 6:
        tick = s.counter()
        time.sleep(0.4)
        if s.state_now()["screens"] != [0]:
            s.tap(ps.TRIANGLE)                       # a last Start opened the pause
            ran = 0
        elif s.counter() == tick:
            s.tap(ps.START)
            ran = 0
        else:
            ran += 1
        if time.time() > end:
            return "the level doesn't start"
    shot("level")
    start, moved, stop, k = s.state_now()["player"]["position"], 0.0, time.time() + seconds, 0
    while time.time() < stop:
        s.hold("sdwa"[k % 4])
        k += 1
        time.sleep(1)
        moved = max(moved, math.dist(start, s.state_now()["player"]["position"]))
    s.hold("")
    shot("walked")
    tick = s.counter()
    time.sleep(1)
    print(f"Nick got {moved:.2f} from where he started; {s.counter() - tick} updates in the last second")
    if moved < 0.5:
        return "Nick didn't move"
    if s.counter() == tick:
        return "the game stands still"
    return None


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    p.add_argument("--elf", default=os.path.join(root, "build", "game", "SLUS_200.37"))
    p.add_argument("--seconds", type=int, default=12)
    p.add_argument("--shots", default=os.path.join(root, "build", "game", "shots"))
    p.add_argument("--iso", default=os.environ.get("RLH_ISO") or next(
        iter(glob.glob(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(ELF))), "*.iso"))), None))
    args = p.parse_args()
    if not args.iso or not os.path.exists(args.elf):
        sys.exit("no disc image: --iso" if not args.iso else f"no {args.elf}: run scripts/build_game.py first")
    os.makedirs(args.shots, exist_ok=True)
    with Boot(args.elf, args.iso) as s:
        before = s.code_differs()
        wrong = play(s, args.shots, args.seconds)
        after = s.code_differs()
    print(f"{os.path.relpath(args.elf)}: {before} words of code in memory weren't the file's at the start, {after} at the end")
    if wrong or before or after:
        print("FAILED: " + (wrong or "the emulator didn't run this file's code"))
        return 1
    print("the game runs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
