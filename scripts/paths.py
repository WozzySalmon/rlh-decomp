"""Where the scripts find the game and the port.

RLH_ELF: the executable (default: SLUS_200.37 in RLH_DATA, the extracted
disc). RLH_PORT: the port's checkout (default: ../run_like_hell_bevy beside
this repository), for its Ghidra symbol export
(local-reference/ghidra-symbols.json, made by its
scripts/check_addresses.py --export) and its R5900 interpreter.

MAIN: this checkout, or, in a git worktree of it (a helper's tree, made by
research/matching-run/gate.py tree), the checkout the worktree was made
from. What git doesn't track is found from there, not from the tree: the
port and `RLH work` beside the checkout, and the replays' cache in build/.
"""
import os
import subprocess
import sys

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
ELF = os.environ.get("RLH_ELF") or (os.path.join(os.environ["RLH_DATA"], "SLUS_200.37") if "RLH_DATA" in os.environ else "")
if not ELF or not os.path.exists(ELF):
    sys.exit("set RLH_ELF to SLUS_200.37, or RLH_DATA to the extracted disc")
