# Matching pass 2, tree fdw1: frame_draw_world (no work.tsv number)

The function the recheck left DIFFERS with a 7-word `match_check.py` gap. Its words were already written; the
behaviour check failed on its stack frame, and the file now carries a commented nudge for it.

| file | before | after | swap_check | match_check |
|---|---|---|---|---|
| src/frame_draw_world.c | DIFFERS (u0005644: at update 47 scratchpad `0x700001fc` is `0x021efcb8`, ours `0x021efc98`) | SAME | `--reaching --updates 300`: SAME on all 395 states the coverage map lists (389 ran the full 300 updates and matched; in 6 the original itself stops earlier, at 124-299 updates, and they matched up to there); ten chunks of 40, logs in `build/pass2/fdw1/reach/` | NO MATCH 7 (ours 107 words, original 110, first at +0x38) |

## What was wrong: the frame, not the calls

The call sequence, the branches and the arithmetic were right; the leaked value was the function's own stack
pointer. In u0005644 the first differing word was the scratchpad word at `0x700001fc`, and the two values there
(`0x021efcb8` for `0x021efc98`) are `0x20` apart: a stack address.

The original's frame is 16 bytes, one saved register (`addiu sp,sp,-16` / `sd ra,0(sp)`, verified at 0x1ad7f8).
Our C reads `game_sub_mode` and `game_state` again after the draw calls (the original rebuilds each address:
`lui 0x41` + `lw` at +0xc0, +0x114, +0x150 and +0x180, verified). Through `include/screen.h`'s names, GCC 2.9
keeps each global's `%hi` page constant in a saved register from its first use to its last across the calls
between them: our object is `subu sp,sp,48` with `mask 0x80030000` (`$s0` holds game_sub_mode's page constant for
the whole function, `$s1` game_state's from the merge after the level compare to the front end's test), so every
callee's stack sits `0x20` lower. The differing pad word holds one of those stack addresses.

Where the frame came from, in `build/pass2/fdw1/`:
- `sc.sh` builds one file in its own scratch include dir in a second or two, which made the shapes below cheap;
  `regprobe.py` runs the update up to the draw pass on the original and on the swapped machine and prints the
  registers and `sp` that differ (`jr ra` offset as its last argument, since the two builds' differs).
- `CFLAGS_EXTRA=-fno-gcse` on the file's own C builds `subu sp,sp,16` and runs SAME on u0005644 at 60 updates: gcse
  is the whole cause. The flag cannot be set per file in the project's build, so the file carries the nudge below.
- `mkreal.py` writes the condition block's variants and `flagreg.py` reads which register the match build's flag
  lands in; that is where the remaining 7 words come from.

## The fix, in the file

The reads after the entry block use the addresses `include/screen.h` gives the two globals, through two local
macros; the compiler cannot share those with the first read, so no page constant stays live across a call. The
instructions per site come out the same as the symbol's (`lui` + `lw`), the frame goes back to 16 bytes and the
callees' stack addresses match. The match build declares these two globals in the game's own form (`lw $N,symbol`,
`include/rlh.h`), where there is no page constant to share, so under `MATCH_BUILD` the macros are the names
themselves: the file keeps the 7-word gap it was given instead of the 17 it has if the literal addresses are used
in that build too.

## What is left (open)

7 words. Four are the 3 and 4 compare's flag: the original keeps it in `$v0` (`daddu v0,zero,zero` at +0x38,
`addiu v0,zero,1` at +0x48, and `beq v0,zero` at +0x50), GCC 2.9 gives `$v1` here. The other three are the
`nop`, `jr ra`, `nop` at 0x1ad9a4..0x1ad9ac that the original's 440 bytes include past its own return; our object
does not emit them.

## Header changes for the lead

None of mine. This tree is at 33c8f8c and the file needs declarations that the lead's eb52b6e commits, so the nine
`include/*.h` files that differ were brought to eb52b6e's content (byte-identical: the `decal_draw`,
`fx_draw_shot_effects`, `ring_fx_draw_jump`, `static_draw`, `motion_blur_update`, `screen_fog_apply`,
`state_draw`, `world_draw_translucent` and `weapon_draw_hook` declarations, and the two `AT` -> `AT_ABS` lines).
They are not a proposal; collecting should take eb52b6e's headers as they are. I also deleted `bolt1-report.md`
and `eds1-report.md` from this tree's root: both are byte-identical to the committed
`research/replay-match/results/{bolt1,eds1}.md`, left over in a reused tree, and at the root they would fail the
gate's new-root-file check. Only `src/frame_draw_world.c` and this file are this batch's.

## Lessons

- For a draw function that DIFFERS at a scratchpad pad word holding a stack address, check the frame size first.
  Two words `0x20` apart, or a pad word holding an address inside the function's own frame, are the frame, not a
  register leak.
- GCC 2.9's gcse shares a global's `%hi` page constant across calls even for a `volatile` read, and builds it at
  the first use. Writing the later reads as the header's address stops that without changing any instruction, and
  `-fno-gcse` proves the cause in one build.
- A fix for the behaviour build need not cost match words: the match build's globals are macros, so guard it with
  `#ifdef MATCH_BUILD`.
