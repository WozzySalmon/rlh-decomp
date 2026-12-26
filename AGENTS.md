# Run Like Hell decomp: rules

C for the game code of Run Like Hell, PS2 US release SLUS-20037, that
behaves the same as the original's. How to build: `README.md`.

## What it is (the owner, 2026-11-06)

- **Behaves the same, not byte-matching.** The owner chose the cheaper
  decomp: a function is done when, swapped in for the original's, the
  game's memory stays the same through real play. Byte-matching is not a
  goal; don't spend time on register choice or instruction order.
- **Game code only.** RenderWare, Sony's libraries, libc, libpng and zlib
  stay as they are.
- **Private.** This repository is the game's code. Never copy its C into
  the port (`../run_like_hell_bevy`), its docs or anywhere public. The
  port may cite what a function does, as it always has.
- **For the port.** Its order of work decides which functions come first.

## The end goal (the owner, 2026-11-13)

- **Every function byte-matched, in the end.** First every function written and
  working (matching, or SAME by `swap_check.py`); then go back and match the
  ones that don't yet, the replay-checked ones included. "Behaves the same" is
  the step on the way, not the finish.

## Forced matches (the owner, 2026-11-19)

- A match made only with a compiler trick (a register pin, an empty or
  move-only `asm`, a `volatile` local) is a forced match: `status.py`
  counts it apart (`match-forced`), since its C shows what GCC did, not
  what was written.
- Matching the functions that don't match yet comes first. Replacing the
  tricks with plain C comes after.
- When no plain C matches, keep the plain C as close as it gets, and mark
  it the way any function that doesn't match is marked: how far off, in its
  comment and its commit. Don't keep the trick to keep the match.
- **A `volatile` the original's programmers probably wrote is plain C.** The
  owner left the last 18 to GPT-6.3 Astra (2026-12-26): 17 are, with the
  shared helpers' in `maths.h`; `translucent_draw_section` stays forced
  (`research/lead/astra/volatile_ruling.md`). A new `volatile` counts as a
  trick until it is ruled on too (`RULED_ORIGINAL` in `status.py`).

## The functions the replays never reach (the owner, 2026-11-08)

- Nothing replays them, so they are written to **match the original byte
  for byte** instead, checked by `scripts/match_check.py` (every word, and
  every address the code uses). The matching trial showed it is cheap:
  `research/matching-trial/`.
- The match build assembles with the game's own assembler, SN Systems'
  `ps2eeas` 1.8.19.316 (found 2026-11-08: `research/matching-run/README.md`,
  "The assembler"); nothing is tolerated.
- A function that doesn't match in its time box is kept in `src/` with
  its closest attempt, marked unchecked: how far off, in its comment and
  its commit.
- Reached functions stay "behaves the same", checked by `swap_check.py`.

## How functions are written

- The compiler is SN Systems' build of EE GCC 2.9-ee-991111 (`991111b/r4`, found 2026-12-24) at `-O2 -G8`
  (`scripts/build.sh`). Sony's build differs in details (`research/lead/sn-compiler.md`): a finding from before that
  date about a near miss, or a trick a file needed, may be the wrong compiler's.
- **C, but a function may be built as C++ when it matches only that way** (the
  owner, 2026-12-23): the line `#define BUILT_AS_CXX` in its file
  (`include/rlh.h`), the code still C. The original was C++ (inferred).
- Use the function's real name from the Ghidra export (the port's
  `local-reference/ghidra-symbols.json`; a one-line note of each is in the
  port's `docs/research/function-notes.tsv`). Never write Ghidra's `FUN_` or
  `DAT_` names in code: name the thing, or ask.
- Structures and globals get real names and live in shared headers, one
  definition each. Say beside a field what it is, or that it's unknown.
- Label each claim in comments and notes verified, inferred or open.
- A matching file declares globals in the game's own form (`include/rlh.h`):
  a header's `AT(...)`, or `AT_ABS(...)` where the game builds the address;
  the original file's own gp-relative data as `OWN(address, declaration)`
  in the file, under the name a header already gives that address, if any.
  A global reached gp-relative only in branch delay slots is another
  file's: a plain `AT(...)` (the game's assembler does the rest).

## Checking

- A function is checked by running it in place of the original's in the
  port's R5900 interpreter (its `scripts/r5900/`), replaying savestates and
  comparing the game's memory with an untouched replay, together with
  which of the original's branches the replay reached.
- A function the replays never reach is checked by `scripts/match_check.py`
  instead: MATCH is done; anything else is unchecked.
- **Never use a held-out savestate** (the port's `scripts/expected.toml`,
  `[holdout]`): only the owner reads anything from those.
- Savestates are in `../RLH work/savestates/`; never commit them, dumps,
  disc files or the toolchain.

## Commits

Small steps, one function or one tool at a time; push each commit.

## Documentation & shared vault

- Keep this file (`AGENTS.md`) to durable rules and invariants. Setup and
  scripts live in `README.md`; live progress counts in `research/status.md`
  (and `build/progress.html` via `scripts/progress_map.py`); handoff history in
  `HANDOFF.md`.
- **Notes never live only in `build/`** (the owner, 2026-12-23): git ignores it,
  and it was deleted once with the lead's notes in it. Notes, near-miss start
  files and helper scripts go in `research/lead/`, committed. `build/` holds
  only what can be made again or lost.
- **Shared decomp Obsidian vault:** `../decomp-vault` (start from `_Index.md`
  or search on demand with `rg`; never auto-load the whole vault). Put
  reusable cross-game notes (EE GCC `2.9-ee-991111`, `ps2eeas`, MIPS R5900,
  PS2 replay/swap-checking) there — never copy private RLH C code into public
  repos.
