# The matching run: the helpers' brief (2026-11-08)

You write C for game functions of Run Like Hell (PS2, SLUS-20037) that the savestate replays never reach, so
nothing can replay them: each must compile to **the original's exact instructions**, checked by
`scripts/match_check.py`. Read `AGENTS.md` (the rules) and `include/rlh.h` (the declaration forms) first, then
`research/matching-trial/README.md` (the trial: what matching takes here, and the compiler rules it learned).

Environment for every command: `export RLH_DATA="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)"`, working
directory `/root/projects/rlh/rlh-decomp`.

## Your batch

The rows of `research/matching-run/batches.tsv` with your batch number, in that order. Several helpers work in
this checkout at once: write only your functions' files and your results file, and only **add** to headers
(below). Don't run git commands that change anything (no commit, stash, checkout, reset, add); the lead commits.

## Each function

1. **Look.** `python3 scripts/fn.py NAME` (the disassembly with calls and globals named, and how often the port
   cites it); the port's one-line note: `grep -P '\tNAME\t' ../run_like_hell_bevy/docs/research/function-notes.tsv`;
   the area's header in `include/` and neighbours already in `src/` (their structs and globals);
   `python3 scripts/gpref.py ADDR` (other users of a gp-relative global); `python3 scripts/callers.py ADDR`.
   Ghidra's decompilation (the `ghidra` MCP tools, `decompile_function`) is a starting point only: it is
   sometimes wrong for EE float instructions (a `div.s` shown as `mov.s`, an `mtc1` as `nop`) and for delay
   slots; trust the raw words. A row with a trial note: start from that file (and its notes in
   `research/matching-trial/results-*.md`), converted to this brief's declarations.
2. **Write** `src/NAME.c`: a header comment (what the function does, each claim labelled verified, inferred or
   open, and the verdict below), the includes, the function. Real names only: never Ghidra's `FUN_`/`DAT_`;
   name what you find.
3. **Check:** `python3 scripts/match_check.py --show src/NAME.c`, then change the C until it says MATCH.
   The match build uses the game's own assembler (SN Systems' `ps2eeas`), so every word counts. `WRONG ADDRESS` means
   the words match but a declaration's address or name is wrong: fix the declaration. `BROKEN` is a build,
   link or rule problem; it says which.
4. **Time box**, counted in `match_check.py` runs for that function: 12 under 256 bytes, 20 under 1 KB, 30
   above. At the box, stop: keep your closest attempt (fewest differing words) as `src/NAME.c`. It must still
   build and link (never BROKEN), and stay your best reading of what the function does.
5. **Record** a row in `research/matching-run/results/BB.md` (BB = your batch).

The verdict in the header comment, first line, after `NAME 0xADDRESS: ` (the final one, never a placeholder:
the lead's recheck reads it):
- `byte for byte the original's (match_check.py: MATCH, DATE).`
- `UNCHECKED (match_check.py: NO MATCH, N words differ, ours X words, original Y; WHAT DIFFERS).`

## Declarations (`include/rlh.h` explains each form)

- **Another file's global** (`lui` + `%lo`, or `lui at` for a store): its header declaration. One the export
  names needs no address (a plain `extern` of that name); an unnamed one gets a name and
  `extern T name AT(0x...);` in its area's header. Search `include/` for the address first: it may have a name.
- **AT or AT_ABS:** GCC builds the address itself (the `lui` into a register of its choosing, scheduled apart
  from the access) for a global the original declared bigger than 8 bytes, and uses the assembler's macro
  (`lui at` for a store; the same register for a load's `lui` and `lw`) for one of 8 bytes or less. When the
  only difference left is that form for one global, switch its header declaration between `AT(...)` and
  `AT_ABS(...)` (an export-named global gets `AT_ABS(its address)`). That changes no other file's normal build;
  the lead rechecks every matched file for the match build.
- **A gp-relative global outside delay slots** (`lw v0,-N(gp)`, or its address taken as `addiu v0,gp,-N`; the
  address is 0x416f70 - N, which `fn.py` prints): the original defined it in this file. Declare it in your file as `OWN(0x..., T name);`, under the
  name a header already gives that address if there is one. Several files may each declare the same one OWN
  (same name, same address).
- **One address, one name:** never declare a second name, or a narrower view, for an address or a record that
  already has one, even to match (search `include/` and `src/` for the address). A record the game uses in several
  ways gets a union of views under its one name (as `menu_block` in `screen.h`); if one needs adding, say so under
  "For the lead".
- **A global reached gp-relative only in branch delay slots** is another file's: the game's assembler writes
  another file's small global gp-relative where GCC put it in a delay slot, and absolute elsewhere, and so does
  ours now. Declare it as any other file's global (`AT`); never give an address a second name to match.
- **Every function declared once, in a header:** your function's prototype goes in its area's header (with its
  address in a comment) unless one is there; a callee without a prototype gets one in its own area's header.
  No prototypes in `.c` files. **Search `include/` for the function's name before adding a prototype:** a second
  one, with other parameter types, breaks every file that includes both headers. **No `AT(...)` on a prototype of a function the export names** (its address is
  known; in the normal build `AT` puts the function's definition in `.data`, and its file can't link). An
  unnamed callee gets a name and `AT(0x...)` on its prototype only while no file defines it.
- **Structs of game data go in headers** (the area's), each field with its offset and whether it is verified,
  inferred or open. A stack frame's layout or a small helper type may stay in the file, commented.
- **Never change an existing declaration** (a type, a field, a prototype's parameters, a name), except the
  AT/AT_ABS switch: other files' built code would change, and some are checked by replays. When one is wrong
  for your function (a prototype with too few parameters, a field's type), write the closest attempt within the
  rules, mark it NO MATCH with that reason, and say so in your results.
- **Headers are shared:** add with small `Edit` calls; if an edit fails because the file changed, read it again
  and retry. Don't reorder or rewrite lines.

## What the trial and earlier runs learned

The trial's rules (its README, "Compiler rules learned") work: read them before your first function. Also:
- Count a `lui` constant's digits; count an `sq` loop by its end value; check delay slots first when a branchy
  function differs.
- The original sometimes reads a register its caller left: inline asm may read it (as
  `src/camera_set_view_window.c` does), noted; never paste the original's instructions as asm.
  An instruction this compiler can't produce from C (VU0's macro ops, the MMI packs such as `pexew`/`ppacw`, `pcpyld`) is written as a short inline asm block doing just that operation, as the game's own source must have (the lead, 2026-11-12; about 100 files already do it for VU0). The ban is on pasting ordinary instructions to force a match.
- `debug_printf` and friends: write the call as the original makes it.
- In inline asm, give every output its own operand (`"=&r"(scratch)` for a temporary): never `"+r"`. GCC 2.9's
  reload fails on an in-out operand ("impossible register constraint") at random, when any header text before the
  function changes (2026-11-09: two boss files broke that way in the normal build).

## Not C, or not this function

Startup assembly, a fragment that jumps into another function's tail, a jump-table case of another function,
or two routines the export merged into one range: write nothing for it; record NOT-C and why (a merged range:
say where the second routine starts). A huge function gets the same time box as any other.

## Before you reply

Run `python3 research/matching-run/names_check.py` (with `RLH_PORT=/root/projects/rlh/run_like_hell_bevy` too): it lists
every address with two names and every function with two prototypes. A line that names something you added is yours
to fix (use the existing name or prototype); the older lines are known.

## Your results file and your reply

`research/matching-run/results/BB.md`:

```
# Matching run, batch BB

| function | verdict | runs | notes |
|---|---|---|---|
| name | MATCH / NO MATCH n / NOT-C / BROKEN | 3 | what it took, or what still differs |

## Header changes
(every line you added or changed in include/, by file; an AT/AT_ABS switch said as such)

## For the lead
(a declaration you think is wrong, a tool problem, a rule that didn't fit)

## Lessons
(a compiler rule you found that the trial's README doesn't have)
```

Your final reply to the lead: at most 15 lines — the counts by verdict, anything in "For the lead". No code, no
file dumps.
