"""trigger_update's branch the replays miss: the watched actor is gone
(actor_by_decl_index returns 0, so nothing is ticked or fired). A trigger
of zeros in empty boot RAM, watching declaration index 5, whose slot in
the table 0x41eb60 is empty at boot. Run:
    RLH_DATA=... python3 research/inputs/trigger_update.py
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "scripts"))
import swap_check as sc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
UPDATE, TRIGGER = 0x19E850, 0x01000000   # a scratch trigger in zeros
ACTOR = 0x70                              # Trigger.actor
CASES = [{"name": "watched actor gone", "entry": UPDATE, "regs": {"a0": TRIGGER},
          "mem": {TRIGGER + ACTOR: 5}, "v0": False}]

if __name__ == "__main__":
    r = sc.check(os.path.join(ROOT, "src", "trigger_update.c"), updates=1, cases=CASES)
    sys.exit({"SAME": 0, "DIFFERS": 1}.get(r["verdict"], 2))
