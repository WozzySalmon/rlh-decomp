"""anim_clip_lookup's branch the replays miss: no clips registered
(clip_table_last -1, the count before a level registers any). Run:
    RLH_DATA=... python3 research/inputs/anim_clip_lookup.py
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "scripts"))
import swap_check as sc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LOOKUP, CLIP_TABLE_LAST = 0x19DE48, 0x41129C
CASES = [
    {"name": "no clips registered", "entry": LOOKUP, "regs": {"a0": 1, "a1": 5}, "mem": {CLIP_TABLE_LAST: 0xFFFFFFFF}},
    {"name": "one entry, no match", "entry": LOOKUP, "regs": {"a0": 1, "a1": 5}, "mem": {CLIP_TABLE_LAST: 0}},
]

if __name__ == "__main__":
    r = sc.check(os.path.join(ROOT, "src", "anim_clip_lookup.c"), updates=1, cases=CASES)
    sys.exit({"SAME": 0, "DIFFERS": 1}.get(r["verdict"], 2))
