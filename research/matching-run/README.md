# The matching run (from 2026-11-08)

The owner's decision (2026-11-08, `AGENTS.md`): the game functions the replays never reach are written to match
the original byte for byte, checked by `scripts/match_check.py`; one that doesn't match in its time box is kept,
marked unchecked. Sonnet helpers in rounds of five, one batch each, as in the helpers' run (`research/helpers.md`).

- `batches.tsv`: the work list, 1144 functions in 63 batches (`make_batches.py`: unreached, no C yet, neighbours
  together, at most 25 functions or 6 KB, the port's cited ones first).
- `brief.md`: what each helper is given.
- `results/BB.md`: each batch's verdicts, header changes and lessons, by its helper.

## The lead, after each round

1. `match_check.py` on every file whose header says MATCH (all rounds so far): all must still match, since a
   helper may switch a global between `AT` and `AT_ABS`.
2. `linkhash.py` before and after the round: every older file hashes the same (headers only grew).
3. Each address has one name: the headers' `AT`/`AT_ABS` and the files' `OWN`.
4. Commits: the round's headers, then one commit per function with its verdict; push.

## Rounds

(none yet)
