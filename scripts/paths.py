"""Where the scripts find the game and the port.

RLH_ELF: the executable (default: SLUS_200.37 in RLH_DATA, the extracted
disc). RLH_PORT: the port's checkout (default: ../run_like_hell_bevy beside
this repository), for its Ghidra symbol export
(local-reference/ghidra-symbols.json, made by its
scripts/check_addresses.py --export) and its R5900 interpreter.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.environ.get("RLH_PORT") or os.path.normpath(os.path.join(HERE, "..", "..", "run_like_hell_bevy"))
ELF = os.environ.get("RLH_ELF") or (os.path.join(os.environ["RLH_DATA"], "SLUS_200.37") if "RLH_DATA" in os.environ else "")
if not ELF or not os.path.exists(ELF):
    sys.exit("set RLH_ELF to SLUS_200.37, or RLH_DATA to the extracted disc")
