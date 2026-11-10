"""Where the port's checkout and its R5900 interpreter are (no game files needed: `paths.py` adds the executable).

MAIN: this checkout, or, in a git worktree of it (a helper's tree, made by
research/matching-run/gate.py tree), the checkout the worktree was made
from. What git doesn't track is found from there, not from the tree: the
port and `RLH work` beside the checkout, and the replays' cache in build/.

REPO: the port's checkout, `RLH_PORT` or ../run_like_hell_bevy beside MAIN.

R5900: the R5900 interpreter the checker runs on, the port's
`scripts/r5900/` (`r5900.py` and the machine it builds with cargo on first
use, into the port's `target/r5900/`). There is one copy, the port's
(2026-11-10; this repository kept its own from 2026-11-07, and the two had to
be kept alike by hand). `RLH_R5900` points at another: the port's
`scripts/r5900/decomp_check.sh` runs this repository's tests on a port
worktree's interpreter that way.
"""
import os
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))


def _main():
    here = os.path.dirname(HERE)
    try:
        common = subprocess.run(["git", "-C", here, "rev-parse", "--path-format=absolute", "--git-common-dir"],
                                capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return here
    return os.path.dirname(common) if os.path.basename(common) == ".git" else here


MAIN = _main()
REPO = os.environ.get("RLH_PORT") or os.path.normpath(os.path.join(MAIN, "..", "run_like_hell_bevy"))
R5900 = os.environ.get("RLH_R5900") or os.path.join(REPO, "scripts", "r5900")
