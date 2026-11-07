"""camera_free_look's paths the replays miss (they reach it once, not held):
the shoulder pair not held (the used blend follows word 21, or not). A
camera actor and a subject of zeros in empty boot RAM. The held path is
open: built this way, the original runs past the step limit (not known
why), so those cases checked nothing and were dropped. Run:
    RLH_DATA=... python3 research/inputs/camera_free_look.py
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "scripts"))
import swap_check as sc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FREE_LOOK, CAMERA, SUBJECT = 0x110B60, 0x01000000, 0x01002000
WORDS = CAMERA + 0x168
PAD_ANALOG, PAD_BUTTONS, STICK_X, STICK_Y = 0x40F778, 0x34FEC0, 0x34FF60, 0x34FF64
F = lambda x: __import__("struct").unpack("<I", __import__("struct").pack("<f", x))[0]
SUBJ = {SUBJECT + 0x90: F(10.0), SUBJECT + 0x94: F(1.0), SUBJECT + 0x98: F(-4.0),
        SUBJECT + 0x80: F(0.0), SUBJECT + 0x84: F(0.0), SUBJECT + 0x88: F(1.0)}
CASES = [
    {"name": "not held, blend 0", "entry": FREE_LOOK, "regs": {"a0": CAMERA, "a1": SUBJECT}, "mem": {}, "v0": False},
    {"name": "not held, blend 1.5", "entry": FREE_LOOK, "regs": {"a0": CAMERA, "a1": SUBJECT},
     "mem": {WORDS + 84: F(1.5)}, "v0": False},
    {"name": "analog, not held", "entry": FREE_LOOK, "regs": {"a0": CAMERA, "a1": SUBJECT},
     "mem": {**SUBJ, PAD_ANALOG: 1, PAD_BUTTONS: 3}, "v0": False},
]

if __name__ == "__main__":
    r = sc.check(os.path.join(ROOT, "src", "camera_free_look.c"), updates=1, cases=CASES)
    sys.exit({"SAME": 0, "DIFFERS": 1}.get(r["verdict"], 2))
