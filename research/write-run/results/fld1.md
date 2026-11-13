# fld1: flashes_draw (0x1bdf30), behaviour fix

Result: `swap_check.py --reaching --jobs 12 src/flashes_draw.c` says **SAME** at the default 600 updates: 383 cases
same; 10 cases stop where the original itself stops (its step limit, 124-521 updates; one at "address outside RAM",
update 495); 332 of 333 instructions ran, 18 of 23 branches both ways (the run is in this tree's scratch, 2026-11-13).
`match_check.py`: NO MATCH, 118 words differ (ours 331 words, original 333). `gate.py self`: OK.

## What was wrong (two separate causes, found in this order)

1. **The stack frame was 16 bytes too small** (the 26 DIFFERS the batch run reported: scratchpad 0x70000118, a stack
   address 0x10 apart). The original is `addiu sp,sp,-256` and saves five float registers (`$f20` to `$f24`); ours
   saved four (`-240`). The flash-record loop reads the record's four float fields (+0x2c, +0x30, +0x34, +0x38)
   into four float registers *before* its "batch full or raster changed" test and its flush calls (verified at
   +0x304..+0x318), so they live across those calls. Ours read them only at the `flash_quad_draw` call. Reading them
   into four locals at the top of the loop body gives the 256-byte frame; every callee's stack is then where the
   original's is. (The frame fix is plain C. It is *not* the `flash_vertices` address: that only changes which
   register holds it.)

2. **A caller-saved register left holding a different value when the function returned.** After the frame fix 2
   cases still differed (u0088634-C2D06b update 140, u0252417-C6D05_V update 385), in the same scratchpad word, now a
   heap pointer instead of a stack address. Registers at the `jr ra` of both machines differ in one register, `$t1`
   (original 0x121df40, a raster pointer; ours an old value). The function that runs next in the draw pass
   (`beam_draw_all`, tail-called by `fx_draw_shot_effects`) stores `$t1` in a packet's unused word. The original
   loads the bound raster into `$t1` (`lw t1,40(sp)` at +0xfc) for the burst loop's compare and nothing after
   overwrites `$t1`; GCC gave ours `$a0`/`$a1` for the same reload.

## The fix, in the file

Plain C, found while getting the code nearer the original (match_check words differing: 324 -> 118):
- the four float fields are read into locals before the batch test (frame 256);
- the bursts and the flash records are read through a pointer variable and an index (`bursts[i].x`,
  `flashes[i].x`). With a bare `particle_bursts[i].x` GCC folds the field offset into the symbol and the record
  address becomes a multiply-add pair; with the pointer it keeps the array's address in a register and the offset in
  the load, as the original does (and the raster stays in a stack slot, `40(sp)`, as in the original);
- the particle step is `if (j > 0) p++;` at the top of the loop body (the original's `movz`);
- the two 16-byte locals at `sp+0` and `sp+16` are two `Vec4f`: position then colour in the burst loop, colour then
  position in the flash loop (verified from the words: `a2`/`a3` are `sp+0`/`sp+16` in one loop and `sp+16`/`sp+0` in
  the other), with the positions copied a float at a time (the original does);
- the flash records' first part (`fresh`, `stamp`) reads through the index, then `flash = &flashes[i]` (the
  original keeps a copy of the pointer from there on).

One **nudge** is left, marked `/* nudge: ... */` in the file: `register int cmp_raster asm("$9")` holds the raster for
the burst loop's compare, so the reload goes to `$t1` as in the original. It is set and used in one expression with
no call between, so no value lives across a call in a caller-saved register. I could not make GCC choose `$t1` in
plain C (variants tried: operand order, `void *` raster, flag variable, ternary, declaration order, `-f` flags to
see the cause: the register choice follows the reload pass's use counts of the temporaries, which shift with
everything else in the function). When the function matches byte for byte, remove it.

## What is left to a byte match (open)

118 words. The differences I saw, in order: the loop-1 flush builds `flash_vertices`' address in `$t2`/`$t1` where
ours uses `$a1`/`$t1` (and so schedules its argument setup differently); `game_camera + 0x80`'s address is built as
`lui t0` + `addiu t0,t0` late in the original and kept in `$s4` across the flash loop by ours (the page-constant
sharing from fdw1's note; a literal address in the normal build would stop it); loop 2's `particle_bursts` base is
held without the folded offset only if a second pointer variable is used (it cost more words elsewhere, so it is not
in); the flash position is copied through a pointer in the original (`addiu v0,s0,16`); `$s6`/`$s7` (burst base and
vertex count) are swapped from the original's since the nudge was added.

## Headers

None changed. (`flash_quad_draw` keeps its pointer signature.)

## Lessons

- A DIFFERS at a scratchpad pad word is not always a frame: after the frame is right, compare the registers of both
  machines at the function's `jr ra` (a probe on `swap_check.replay`: hook
  the `jr ra` of both with `machine.watch`, print every register that differs; the script is not kept). A dead temporary the next function
  stores into a packet shows up there.
- The frame size is set by how many float registers the loop needs across its calls; look at which values the
  original loads *before* the calls (`lwc1 $f20..` early), not only at the saved-register list.
