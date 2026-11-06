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

## How functions are written

- The compiler is EE GCC 2.9-ee-991111 at `-O2 -G8` (`scripts/build.sh`).
- Use the function's real name from the Ghidra export (the port's
  `local-reference/ghidra-symbols.json`; a one-line note of each is in the
  port's `docs/research/function-notes.tsv`). Never write Ghidra's `FUN_` or
  `DAT_` names in code: name the thing, or ask.
- Structures and globals get real names and live in shared headers, one
  definition each. Say beside a field what it is, or that it's unknown.
- Label each claim in comments and notes verified, inferred or open.

## Checking

- A function is checked by running it in place of the original's in the
  port's R5900 interpreter (its `scripts/r5900/`), replaying savestates and
  comparing the game's memory with an untouched replay, together with
  which of the original's branches the replay reached.
- **Never use a held-out savestate** (the port's `scripts/expected.toml`,
  `[holdout]`): only the owner reads anything from those.
- Savestates are in `../RLH work/savestates/`; never commit them, dumps,
  disc files or the toolchain.

## Commits

Small steps, one function or one tool at a time; push each commit.
