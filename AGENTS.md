# Run Like Hell decomp: rules

C for the game code of Run Like Hell, PS2 US release SLUS-20037. It compiles
to the original's code byte for byte and builds the whole game. How to build:
`README.md`. The state of the work and what could come next: `HANDOFF.md`.

## What it is

- **Every function byte-matched** (the owner, 2026-11-13). Done but for three,
  which are 2, 4 and 5 instructions off (`research/matching/open/`).
- **Game code only.** RenderWare, Sony's libraries, libc, libpng and zlib
  stay as they are.
- **Private.** This repository is the game's code. Never copy its C into
  the port (`../run_like_hell_bevy`), its docs or anywhere public. The
  port may cite what a function does, as it always has.

## Changing the code

- **Run `scripts/check.sh` before every commit** (about half a minute). It
  fails when a file stops matching, or when the whole game no longer builds
  as the disc's file.
- **A file that matches doesn't say so.** Its comment starts with what the
  function does. A file that doesn't match starts with `UNCHECKED (...)` and
  how far off it is.
- A comment's "Written this way to match" says what the compiler needs. Read
  it before tidying the code under it.
- When a file's own strings or tables change, run
  `scripts/build_game.py --layout` too.
- Small steps, one function or one tool at a time; push each commit.

## How functions are written

- The compiler is SN Systems' build of EE GCC 2.9-ee-991111 (`991111b/r4`) at
  `-O2 -G8`, the assembler SN Systems' `ps2eeas` 1.8.19.316
  (`research/matching/compiler.md`).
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
- Globals are declared in the game's own form (`include/rlh.h`): a header's
  `AT(...)`, or `AT_ABS(...)` where the game builds the address; the original
  file's own gp-relative data as `OWN(address, declaration)` in the file,
  under the name a header already gives that address, if any. A global reached
  gp-relative only in branch delay slots is another file's: a plain `AT(...)`.

## Forced matches (the owner, 2026-11-19)

- A match made only with a compiler trick (a register pin, an empty or
  move-only `asm`, a `volatile` local) is a forced match: `status.py`
  counts it apart (`match-forced`), since its C shows what GCC did, not
  what was written.
- When no plain C matches, keep the plain C as close as it gets and mark the
  file `UNCHECKED`. Don't keep the trick to keep the match.
- **A `volatile` the original's programmers probably wrote is plain C.** The
  owner left the last 18 to GPT-6.3 Astra (2026-12-26): 17 are, with the
  shared helpers' in `maths.h`; `translucent_draw_section` stays forced
  (`research/matching/volatile-ruling.md`). A new `volatile` counts as a
  trick until it is ruled on too (`RULED_ORIGINAL` in `status.py`).

## Replaying savestates

- `scripts/swap_check.py` runs a function in place of the original's in the
  port's R5900 interpreter (its `scripts/r5900/`) and compares the game's
  memory. It is how a change that doesn't match can still be shown to behave
  the same.
- **Never use a held-out savestate** (the port's `scripts/expected.toml`,
  `[holdout]`): only the owner reads anything from those.
- Savestates are in `../RLH work/savestates/`; never commit them, dumps,
  disc files or the toolchain.

## Notes and the shared vault

- This file holds the rules; `README.md` setup and scripts; `HANDOFF.md` where
  things stand; `research/README.md` what each note is. The counts are in
  `research/status.md` (generated).
- **Notes never live only in `build/`** (the owner, 2026-12-23): git ignores
  it, and it was deleted once with notes in it. `build/` holds only what can
  be made again or lost.
- **Shared decomp Obsidian vault:** `../../decomp-vault` (start from `_Index.md`
  or search on demand with `rg`; never auto-load the whole vault). Put
  reusable cross-game notes there (EE GCC, `ps2eeas`, MIPS R5900, PS2
  replays). Never copy this repository's C into a public repo.
