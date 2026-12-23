# The clean-up pass: the helpers' brief (2026-11-16)

Every file in your batch already compiles to the original's exact instructions: `scripts/match_check.py` says
MATCH. Your job is to make the C easier to read **without changing one instruction**. A strict script judges the
result: any file that doesn't MATCH afterwards fails the gate.

## Before you start

- Working directory: **your own tree**, the path your task names (`/root/projects/rlh/rlh-decomp/build/trees/cNNN`).
  Every path on this page is inside it. Never change anything in `/root/projects/rlh/rlh-decomp` itself.
- Environment for every command:
  `export RLH_DATA="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/rlh/run_like_hell_bevy`
- Read `AGENTS.md` (the rules) and `.pi/APPEND_SYSTEM.md` (the standing rules: they hold here, with this page's
  differences).
- Scratch files only in `build/pass2/cNNN/`. Save each file before you change it:
  `cp src/NAME.c build/pass2/cNNN/NAME.c.orig`.
- Check a file with `python3 scripts/match_check.py src/NAME.c`. Run it after every change. Up to 40 runs a file.

## What to do in each file

Your task names the job. The jobs:

- **goto**: replace each `goto` and its label with plain C (`if`/`else`, `while`, `for`, `do { } while`, `break`,
  `continue`, `return`) wherever the file still matches. A `goto` that can't go without losing the match stays.
  Then the comment: say which gotos are left and why ("needed for the match: without it N words differ"), and
  remove any text that describes gotos you took out.
- **unknown**: your task names one header. For each `unknown_*` field of its structs that some `src/*.c` file
  reads or writes (find the uses by the struct's type, not by the bare name: many structs have an `unknown_28`),
  work out what it is from how the code uses it (and the original's code, the port's `docs/` and
  `local-reference/` notes, read only), and rename it in the header and in every src file that uses it. A field
  nobody uses, or whose role you can't tell, stays `unknown_*`. Say beside each renamed field what it is and
  label the claim verified or inferred. Here you may change your header and any `src/*.c` file (every one of them,
  replay-checked or not, must compile to exactly the same code). Check that with `scripts/linkhash.py`: before
  any change, `python3 scripts/linkhash.py build/pass2/cNNN/before.txt`; after, `python3 scripts/linkhash.py
  build/pass2/cNNN/after.txt` and `diff` the two: no line may differ. Never change a field's offset, size or type.
- **numbers**: your task names one kind of raw number (for example the render-state codes passed to
  `RwRenderStateSet`, or the actor message numbers) and the one header that owns their names. Give each value a
  name there (`#define NAME value`, or an enum where the header already uses one), with a comment that says what
  it is, labelled verified or inferred; then replace the raw number with the name in every `src/*.c` file where
  it means that thing. Only where you are sure it means that thing: the same number used for something else stays.
  A value whose meaning you can't tell gets no name. Library names: for RenderWare's own constants use
  RenderWare's public SDK names (`rwRENDERSTATEZTESTENABLE` and the like). Every file, matching or not, must
  compile to exactly the same code: the same linkhash check as the unknown job.
- **offsets**: your task names a list of files. In each, find the reads and writes by raw byte offset
  (`*(int *)((char *)x + 0x44)`, `#define F(off) ...` macros and the like) and replace each with the named field of
  the struct `x` really points at, where a header already names that field at that offset (check the offset
  comment beside the field, and the struct's size and type). Cast the pointer once to that struct type if it isn't
  one already. An offset with no named field stays as it is: list it in your results (file, line, pointer, offset,
  what you think it is) so the lead can add the field later. Change only your batch's `src/` files: never a header.
  Every file, matching or not, must compile to exactly the same code: the same linkhash check as the unknown job.
- **ties** (2026-11-18): your task names a list of files. Each has `asm` statements with a read-write operand,
  `"+m"(x)` or `"+r"(x)`, which this project no longer writes (the gate refuses new ones). For each: first try
  removing the whole statement if it is an empty `asm` (no instructions in its string); keep the removal only when
  the file still matches. Otherwise rewrite the operand in the tied form: the output `"=m"(x)` (or `"=r"(x)`), and
  an input `"0"(x)` whose digit is that output's position among the outputs (count from 0, left to right). An asm
  with real instructions in its string keeps them unchanged; only the operand list changes, and every `%N` in the
  string must still name the same operand (inputs are numbered after all the outputs, so adding an input never
  shifts an output's number, but check). Example: `asm("" : "+m"(t));` becomes `asm("" : "=m"(t) : "0"(t));`.
  Fix comments that describe the old form. Results: one row a file `| function | +m/+r before | after | removed
  | rewritten | notes |`.
- **fields** (2026-11-18): your task names one or more offsets batches. Their results, read only, are in the main
  checkout: `/root/projects/rlh/rlh-decomp/build/pass2/oNNN/results.md`, the second table ("offsets left"). For each
  row there, decide whether the pointer really points at a struct that a header already defines (check the
  struct's size and the offsets of its fields). If it does, and the header has an `unknown_*` filler or array
  covering that offset, give the word its own named field: split the filler around it so that **every other field
  keeps its offset and the struct keeps its size** (write each new piece's offset in its comment, as the header
  does), and say beside the new field what it is, labelled verified or inferred. Then read it by name in the
  row's file, where that leaves the file's code the same. A row about a function's own stack frame, a block with no
  struct yet, or a RenderWare struct in `renderware.h` stays as it is (list it). A field that already exists
  (an earlier batch named it) only needs the file's read changed. Change only the headers and `src/` files these
  rows name. Other helpers work on other offsets batches at the same time and may edit the same header: keep each
  edit to the lines of your fields. Every file, matching or not, must compile to exactly the same code: the same
  linkhash check as the unknown job. Results: `| header | struct | offset | new field | files changed | what it
  is, verified or inferred |`, then a table of the rows left, each with why.
- **misc** (2026-11-18): your task lists items, each a file and one thing to make plainer (from the lead's notes).
  Do each item in its own file; a matching file must still MATCH, and every file's built code must stay the same
  (the linkhash check, as in the unknown job) unless the item says otherwise. An item you cannot do without
  changing the code: put the file back and say what you tried. Results: one row an item `| file | item | done or
  not | what changed, or what was tried |`.
- In every file you touch for the goto job, also take out any register pin (`register T x asm("$N")`) or empty `asm` statement
  that is no longer needed (try each: keep its removal only when the file still matches), and fix the comments
  that described them.

## Rules

- **The behaviour must stay the same.** A MATCH guarantees that: same instructions, same behaviour. Never keep a
  file that doesn't match.
- Write your results only in your scratch directory: nothing under `research/`.
- Change only your batch's `src/` files. Never `include/`, `scripts/` or other files. No new files in `src/`.
- Keep the first line's verdict exactly as it is (`byte for byte the original's (match_check.py: MATCH, DATE, ...`).
  You may shorten or reword the reason after the date, if it still tells the truth about the file. Keep lines at
  most 115 characters (`python3 scripts/wrap_first_line.py --check src/NAME.c`).
- Comments: plain words, short sentences, one idea each. Say what the code does, not the history of the attempts.
- A file you can't improve goes back exactly as it was (`cp build/pass2/cNNN/NAME.c.orig src/NAME.c`).
- No git commands that change anything. No `/tmp`, no `/dev/null` redirects of files you write, no symlinks, no
  subagents. Never run `scripts/swap_check.py`.

## Before you reply

1. `python3 scripts/match_check.py src/A.c src/B.c ...`, naming each of your batch's files (not `src/*.c`, which is every file): every one MATCH.
   For the unknown job: match_check.py on every matching file you changed, and the linkhash diff empty.
2. `python3 scripts/wrap_first_line.py --check` on them: nothing to wrap.
3. Write `build/pass2/cNNN/results.md` (for the unknown job: one row a field: `| struct | old name | new name |
   files changed | what it is, verified or inferred |`). For the offsets job, one row a replaced offset `| file | pointer + offset | field now used |`, then a second table of the offsets left. For the goto job, one row a file: `| function | gotos before | gotos after | pins/asm removed |
   what changed, and why any goto stayed |`.
4. Reply with that table.
