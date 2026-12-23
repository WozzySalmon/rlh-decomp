# The writing run: the helpers' brief (2026-11-11)

Of the 2,701 game functions, 149 have no C yet. All of them are reached by the savestate replays (most by the draw
pass, which replays `frame_draw_world` after each update). **Your job: write each function of your batch as C that
behaves exactly like the original, in a new file `src/NAME.c`, and prove it:**

1. **Best: it matches byte for byte.** `scripts/match_check.py` says MATCH. A match proves every path, so try for
   it first: the compiler and the tools are the matching run's, and most functions here match with work.
2. **Otherwise: it behaves the same on the replays.** `scripts/swap_check.py --reaching src/NAME.c` runs the game
   with your function in place of the original's over every replay that reaches it and compares the whole memory
   after every update; it must say SAME. A file that doesn't match must be SAME, or it can't be taken.

A strict script judges the result (`research/matching-run/gate.py`), so only what it can check counts.

## Before you start

- Working directory: **your own tree**, the path your task names (`/root/projects/rlh/rlh-decomp/build/trees/wNN`).
  It is a whole checkout that only you work in, and every path on this page is inside it. Never change anything in
  `/root/projects/rlh/rlh-decomp` itself. Environment for every command:
  `export RLH_DATA="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/rlh/run_like_hell_bevy`
- Read `AGENTS.md` (the rules); `research/matching-run/brief.md` (the first matching pass's brief: its sections
  "Declarations" and "What the trial and earlier runs learned" apply to you); **`research/matching-run/pass2/brief.md`,
  the section "What earlier batches of this pass learned"** (the compiler's habits: read it before your first
  compile); and the "Compiler rules learned" in `research/matching-trial/README.md`. Where they differ from this
  page, this page wins.
- Your batch: `python3 research/matching-run/gate.py batch wNN` lists its functions. `research/write-run/work.tsv`
  has the same rows (address, size, how much of it the replays run, whether the port cites it).
- Make a scratch directory `build/pass2/wNN/` and keep every scratch file there. **Never write files anywhere
  else** (not `/`, not `/tmp`, not the port's checkout).

## What the first 70 batches kept finding (2026-11-12)

Check these first; each was rediscovered in many batches:

- **Globals the original reaches gp-relative** (one `lw`/`sw`/`addiu` off `gp`, where ours builds the address with
  `lui`): the original file's own data, declared in the file with `OWN(address, declaration)`.
  `python3 scripts/own_fix.py src/NAME.c` lists the OWN lines the function needs (from the original's words, with
  the declaration copied from the header; a global reached gp-relative only in delay slots is another file's and
  stays a plain AT). In 39 of the first 56 batches this was part of the fix.
- **`int` where the original is `void`**: a function whose last call is a jump (`j`, a sibling call) and whose
  callers never read v0. `python3 scripts/void_scan.py --all | grep NAME` counts how its call sites in the original
  treat the result (dead / read / unknown). A changed return type is a header proposal.
- **The kind's own record at +0x168**: the original often builds that base once (`addiu sN,actor,360`) and reads
  the fields off it; write `KindData *d = (KindData *)ACTOR_DATA(actor);` (include/actor.h) and read through `d`.
  Inline per use, GCC folds each field into one offset off the actor instead.
- `sndcmd_arg` takes a `short` (the original sign-extends at every call); no cast needed at the call.
- **Compiler nudges, a last resort** (the owner, 2026-11-12): a register pin (`register int x asm("$17");`) or an
  empty `asm` statement (`asm volatile("" ::: "memory");`) writes no instruction but steers GCC. Use one only after
  the plain C shapes above have failed, and put a comment on that line or the line before it saying why
  (`/* nudge: ... */`). They are allowed, and counted (`scripts/status.py`: matches with a compiler nudge); a later
  pass tries to replace them with plain C. Pasting the original's instructions as `asm` stays banned.
- **Never pin a value that lives across a call to a caller-saved register** (`$1`-`$15`, `$24`, `$25`, `$f0`-`$f19`;
  2026-11-12, batch w24): GCC 2.9 assumes the pinned register survives the call, so the code after it reads what the
  callee left there (a `$6` pin on a pointer used after two calls built a GS register from garbage in one replay).
  Pins to `$16`-`$23` and `$f20`-`$f31` hold across calls; a caller-saved pin is safe only with no call between the
  value's set and its last use, or in a file that MATCHes (its code is then the original's).
- Control flow shape is the usual rest: one shared `return` (`goto out`, `break`) where the original has one
  epilogue, a `switch` where it has a compare tree, cases and if/else arms in the original's block order.

## Each function

1. Read the original: `python3 scripts/fn.py NAME` (its disassembly with calls and globals named). The port's
   one-line note of it: `grep NAME /root/projects/rlh/run_like_hell_bevy/docs/research/function-notes.tsv` (read only).
   Its neighbours in `src/` (the functions just before and after it in address order were one source file) show
   the records, globals and headers it uses: copy their `#include`s.
2. Find what it uses in `include/`: records (`grep -n "0x2c33f8\|NAME" include/*.h`), globals by address, its
   callees' prototypes. **Its own prototype** may be there already (`grep -n "NAME" include/*.h`); if not, add it
   (below).
3. Write `src/NAME.c`: a comment first, `/* NAME 0xADDRESS: what it does, in a sentence or two. */`, then the
   includes, then the function. Name every local and field for what it is. Label claims verified, inferred or open.
4. `python3 scripts/match_check.py --show src/NAME.c` shows the diff instruction by instruction (`!` marks a
   differing word). Change the C, run again. Up to **40 match_check runs per function** (scratch builds don't count).
5. **On MATCH:** `python3 scripts/verdict.py --adopt src/NAME.c --why "written"` writes the verdict into the first
   line (`byte for byte the original's (match_check.py: MATCH, DATE, written).`).
6. **Not a match after 40 runs (or it is clearly far off):** keep the version that is closest, as correct C. It must
   not carry a verdict: its first line is the plain comment of step 3 (never run `verdict.py` on it). Then
   `python3 scripts/swap_check.py --reaching --jobs 4 src/NAME.c` (under a minute, mostly). **It must say SAME.**
   On DIFFERS it names the update and the memory that differed: your C does something the original doesn't. Find
   it in the disassembly and fix it (a swapped field, a wrong constant, a missed store, a float literal's last
   digit), and run it again. A file that is never SAME isn't taken: say so in your results.
   **"The DMA sent other data this update"** (from 2026-11-12 the check also compares every packet the draw pass
   sends, and the scratchpad): run `python3 scripts/dma_diff.py src/NAME.c --state CASE --update N` (the case and
   update swap_check named) to see the words that differ, where they are, and both values. Then find which store
   of yours wrote that word. (A pointer that differs, a stack address against a heap one, means your C passes a
   local where the original passes a record, or the reverse.)
   Run it on one or two cases first (`--state CASE --updates 60`): with `--jobs 4` the whole set takes long
   while other helpers run. The lead reruns every file at 600 updates.
7. The code must build (never BROKEN) and must be a correct reading of the function, not only something that
   happens to pass.

Large functions (over 1 KB): get the structure right first (calls, loops, branches, in the original's order),
check that it is SAME, then work on matching. A SAME file is worth keeping even if it never matches.

## Declarations: what you may add to `include/`

Unlike the matching passes, this run adds code, so it may add declarations. **Only add, never change or delete:**

- **Allowed:** a prototype for one of your batch's functions, or for a function your code calls that has none; a
  new global (`extern TYPE name AT(0xADDRESS);`, or `AT_ABS` where the original builds the address with
  `lui`/`addiu`, as `include/rlh.h` says); a new record type (`typedef struct { ... } Name;`, a comment on each
  field: what it is, or that it is unknown); naming part of an unnamed pad in an existing record (`pad[0x20]`
  split into named fields at the same offsets, the record's size unchanged), when nothing else uses those bytes
  yet. The gate rebuilds every other file and fails if any one's code changes, so an addition that moves anything
  is caught.
- Put each in the header that the function's neighbours and callers already include (one place each). **Before
  adding a name, search for its address and its name** in `include/` (`grep -rn "0x2c33f8" include/`): one name per
  address, one prototype per function (`research/matching-run/names_check.py` checks both, and the gate fails a
  new duplicate).
- **Add at the end of the header's section that fits, not at the end of the file**: other helpers add to the same
  headers at the same time, and the lead merges the trees; two additions at the same spot conflict.
- **A change to anything already declared** (a type, a parameter, `AT` to `AT_ABS`, a field's type or name) goes to
  the lead as a proposal, as `research/matching-run/pass2/brief.md` ("When a header is the problem") says, under
  `build/pass2/wNN/proposal/`. Your file must build and be SAME (or match) against the real headers.

## The rules (the gate fails your batch on any of these)

- **Create only your batch's `src/NAME.c` files** (exactly `src/NAME.c`, NAME the function's name from the work
  list), add to `include/*.h` as above, and write your results file `research/write-run/results/wNN.md`. Nothing
  else: never edit another `src/` file, `scripts/` or anything else.
- **No git command that changes anything** (no commit, add, stash, checkout, reset, restore). `git diff` and
  `git log` are fine.
- **No declarations in `.c` files**: no `extern`, no function prototypes. (`OWN(...)` for the file's own
  gp-relative data is allowed, as `include/rlh.h` says, and `static` helpers.)
- **Never write Ghidra's names** (`FUN_...`, `DAT_...`, `LAB_...`, `PTR_...`) in code or comments: name the thing.
- **Never `"+r"` in inline asm.** Never paste the original's instructions as inline asm.
  An instruction this compiler can't produce from C (VU0's macro ops, the MMI packs such as `pexew`/`ppacw`, `pcpyld`) is written as a short inline asm block doing just that operation, as the game's own source must have (the lead, 2026-11-12; about 100 files already do it for VU0). The ban is on pasting ordinary instructions to force a match.
- Never touch `../run_like_hell_bevy` (reading it is fine), any savestate, or `../RLH work`.

## Before you reply

1. `python3 research/matching-run/gate.py self src/A.c src/B.c ...` (your files): it must say `self check: OK`.
   (It accepts a file with no verdict that doesn't match: those are judged by the swap check.)
2. Write `research/write-run/results/wNN.md`:

       # Writing run, batch wNN

       | function | result | match_check runs | how it was proven, or what is left |
       |---|---|---|---|
       | NAME | MATCH | 12 | ... |
       | NAME | SAME, NO MATCH 31 | 40 | swap_check SAME over N cases; left: ... |

       ## Declarations added
       (each: the header and the line; or "none")

       ## Header changes for the lead
       (proposals for existing declarations, as in pass 2's brief; or "none")

       ## Lessons
       (a compiler behaviour you learned that would help on other functions; or "none")

3. Your final reply, at most 10 lines: each function's result, and any header change you propose.
