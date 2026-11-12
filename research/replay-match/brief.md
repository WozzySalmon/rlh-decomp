# Matching the replay-checked functions: the helpers' brief (2026-11-11)

817 game functions have C that the savestate replays check: with each one swapped in, the game's memory stays the
same as the original's through real play (`scripts/swap_check.py`: SAME). But the replays run only part of each:
24% of their instructions never run, and nothing checks those. **A function that compiles to the original's exact
instructions is proven on every path.** Your job: change your batch's files until `scripts/match_check.py` says
MATCH. A strict script judges the result (`research/matching-run/gate.py`), so only a match counts.

**Only a MATCH is kept.** A file you leave not matching must go back exactly as it was (the gate fails a changed
replay-checked file that doesn't match): there is no "closer" here.

## Before you start

- Working directory: **your own tree**, the path your task names (`/root/projects/rlh-decomp/build/trees/rNNN`). It
  is a whole checkout that only you work in, and every path on this page is inside it. Never change anything in
  `/root/projects/rlh-decomp` itself. Environment for every command:
  `export RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/run_like_hell_bevy`
- Read `AGENTS.md` (the rules); then **`research/matching-run/pass2/brief.md`**: its sections "Each function",
  "What earlier batches of this pass learned", "When a header is the problem" and the rules all apply to you, with
  the differences on this page (where they differ, this page wins). Then the "Compiler rules learned" in
  `research/matching-trial/README.md`.
- Your batch: `python3 research/matching-run/gate.py batch rNNN` lists its functions as they are now; skip any it
  says already match. `research/replay-match/work.tsv` has the same rows.
- These files were written for the replays, not for matching: they are correct, but often written freely (other
  locals, other statement order, a helper function inlined by hand). Expect bigger changes than in pass 2. **Keep
  what the function does exactly the same**: the replays proved it on their paths.
- Make a scratch directory `build/pass2/rNNN/` and keep every scratch file there. **Never write files anywhere
  else.** Save each file before you change it: `cp src/NAME.c build/pass2/rNNN/NAME.c.orig`.

## The differences from pass 2's brief

1. **Up to 40 match_check runs per function** (scratch builds and `scripts/cmp.py --show` don't count). Stop at
   MATCH, or at 40, or sooner when it is clearly far off (over 100 words differ after 20 runs).
2. **On MATCH:** `python3 scripts/verdict.py --adopt src/NAME.c --why "since ..."` (what made it match) writes the
   verdict on the first line. These files have no verdict yet; that is the command that gives one.
3. **No match:** `cp build/pass2/rNNN/NAME.c.orig src/NAME.c`, exactly. Note in your results how close you got and
   what was left: the next pass starts from that.
4. A header change that makes one match goes to the lead as a proposal (pass 2's "When a header is the problem",
   with `build/pass2/rNNN/proposal/`). **A proposal must not change what any function does**; the lead rechecks
   every replay-checked file whose code it changes.
5. Your results file is `research/replay-match/results/rNNN.md`.

## Before you reply

1. `python3 research/matching-run/gate.py self src/A.c src/B.c ...` (your files): it must say `self check: OK`
   (an unchanged file with no verdict is OK; a changed one must match).
2. Write `research/replay-match/results/rNNN.md`:

       # Matching the replay-checked, batch rNNN

       | function | before | after | runs | what made it match, or how close and what is left |
       |---|---|---|---|---|
       | NAME | NO MATCH 12 | MATCH | 9 | ... |
       | NAME | NO MATCH 80 | put back (best 31) | 40 | ... |

       ## Header changes for the lead
       (each: the header, the exact old and new line, what match_check said with it, and that the proposal is in
       build/pass2/rNNN/proposal/; or "none")

       ## Lessons
       (a compiler behaviour you learned that would help on other functions; or "none")

3. Your final reply, at most 10 lines: each function's before and after, and any header change you propose.
