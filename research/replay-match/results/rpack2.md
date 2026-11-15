# Matching the replay-checked, batch rpack2

The float-quad pack group, second try: the four `mul.s` inside the pack's one asm block (the owner, 2026-11-15).
bolt_node_render was worked first to its closest, then the block was carried to the others as a `PACK_QUAD` macro
in each `.c`. None of the seven matches, so every `src/` file is back exactly as it was at HEAD; the closest
versions are in `build/pass2/rpack2/NAME.best.c`.

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| bolt_node_render | NO MATCH 180 | put back (best 35) | 4 | The one asm block gives the pack's 13 words (mul.s / mfc1 / pexew / mul.s / mfc1 / ppacw) at +0x274 exactly, and with the other changes below the function went 180 -> 35 of 289 words (ours now the original's 289 length; cmp.py showed the steps: 85 at the given nearstart2 base, 41 with the one-block pack and the pushes' pins, 35 at the end). Left, all fine-grained: the prologue's `addiu a1,zero,-16` and `ori a0,a0,0x501` are one insn apart in the wrong order (2 words); the view-window quad's `sw zero,8(sp)`/`sw a1,12(sp)` come out in the other order whatever their source order (2); the colour quad's four `lbu`/`mtc1`/`cvt.s.w` groups are still one load out of place (11: ours finishes the first value's cvt before `lbu 0x46` and puts the second factor's `li.s` before `lbu 0x44`, the original has `lbu 0x44`, `li.s $f6`, `lbu 0x46`, cvt, `lbu 0x45`, `lbu 0x47`); the reference block reloads the flags byte (`lbu v0,43(s0)`) where the original masks the value already in `v0` (`andi v0,v0,0xff`) (6); and the last two pushes keep the cursor in `a0` and the second word in `v0` where the original has the cursor `v0` and the word `v1` (14). Nudges used, each on its line: the `"memory"` barrier before `rwsky_dma_open_packet` (the save order, worth 5), the `"memory"` barrier after the flags-byte store (5), `register ... mask asm("$2")` in each arm of the `draw_state_bits` if/else (8), `register int uses asm("$3")` for `owner->uses` (3), `register int one asm("$2") = 1` for `++buffer[1] == one` (5), `lo`/`word` pinned to `$3` in the address push (5), and an empty `asm("" : : "f"(va))` after the first colour byte (1). Best build `build/pass2/rpack2/bolt_node_render.best.c`. |
| fx_mat_bridge | NO MATCH 404 | put back (best 322) | 3 | The colour quad's 13 words at +0x394 are the original's with the one asm block, word for word, registers included; with it and with `mode = instance->draw_flags & 7;` read before the `0x6c0303fd` tag push (the original reads it before that word, which puts the tag's `dli` in `v1`) the file went 404 -> 327 -> 322 (ours 549 words, original 553). Left: from +0x440 on, the matrix-row pushes and the mode block's clipper globals are in other registers, about 300 words of cascade. Best build `build/pass2/rpack2/fx_mat_bridge.best.c`. |
| fx_pipeline_node_render | NO MATCH 430 | put back (best 371) | 3 | The colour quad at +0x4f8 is the original's 13 words (same block; its four `lbu` groups also come out in the original's order 0x44,0x46,0x45,0x47, which the two-block shape did not give), 430 -> 371 (ours 633, original 631). Left: the same matrix/bone push cascade r815 found from +0x5bc on. Best build `build/pass2/rpack2/fx_pipeline_node_render.best.c`. |
| static_bridge | NO MATCH 387 | put back (best 211) | 3 | Starting from batch r797's 220-word version, the one asm block at +0x2e0 is the original's 13 words and brought it to 211 (ours 396 words against the original's 423; the file is 27 words short, so everything after the pushes is shifted). Left: the function's own 27-word gap (the size loop and the draw-state pushes). Best build `build/pass2/rpack2/static_bridge.best.c`. |
| world_material_bridge | NO MATCH 571 | put back (best 568) | 3 | The one asm block is a wash here: 569 against rpack1's 568 (the block's words are the original's, but the pushes before it are still 2 words short, so nothing around it lines up). Kept rpack1's `wmb1.c` as the best known. |
| overlay_node_render | NO MATCH 600 | put back (best 591) | 3 | The one asm block changes nothing countable: 591 both ways (rpack1's `ovl1.c` stays best; its pack block already sat 2 words early). |
| fx_static_node_render | NO MATCH 955 | put back (best 948) | 3 | The one asm block is one word worse (949 against 948): the frame is still 16 bytes too big and the file 11 words short, so the pack lands 4 words early. Kept rpack1's `fxs1.c`. |

## Header changes for the lead

none

## Far off

- bolt_node_render: register choice: 35 words, all listed in the table (prologue pair, view-quad stores, colour load
  interleave, flags byte reload, last two pushes' cursor/word).
- fx_mat_bridge: register choice: 322 words; the matrix-row pushes and the mode block's clipper globals from +0x440 on.
- fx_pipeline_node_render: register choice: 371 words; the same push cascade from +0x5bc on.
- static_bridge: other: 211 words; the file is 27 words short of the original's 423 (the size loop and the
  draw-state pushes), so every push after them differs.
- world_material_bridge: register choice: 568 words; the pushes before the colour quad are 2 words short.
- overlay_node_render: register choice: 591 words; the prologue's save order and the pushes.
- fx_static_node_render: stack frame: 948 words; 16 bytes too big, and 11 words short.

## Lessons

- **The one asm block is the original's pack, word for word.** With the four `lbu`/`mtc1`/`cvt.s.w` in C and one
  `asm` holding `mul.s $f5,%5,%7 / mul.s $f4,%3,%6 / mfc1 / mfc1 / pexew / pexew / mul.s / mul.s / mfc1 / mfc1 /
  ppacw`, the 13 words plus the `sq` are equal at bolt_node_render +0x274, fx_mat_bridge +0x394,
  fx_pipeline_node_render +0x4f8 and static_bridge +0x2e0, registers included (`$f5`/`$f4` clobbered, values
  `$f3`/`$f2`/`$f1`/`$f0`, factors `$f7`/`$f6`, word `$2`, pair `$3`). The macro is `PACK_QUAD(W,T,VA,VB,VC,VD,K,KA)`
  in each of those four files.
- **It does not by itself give the original's load interleave.** All six inputs dying at one asm still leaves the
  compiler emitting both factor `li.s` groups before the first `lbu` and finishing the first value's `cvt.s.w` one
  load early (bolt: 11 words at +0x228). An empty `asm volatile("" : : "f"(va))` after the first byte recovers one
  position (41 -> 40 there). If the site matters later, the shape to try is one asm block that also holds the
  `lbu`/`mtc1`/`cvt.s.w` (rpack1's `boltdiag2.c`), which is a rule question, not a C question.
- **A `"memory"` barrier before the first `rwsky_dma_open_packet` restores the original's prologue.** Without it
  the compiler hoists `addiu a1,zero,-16` above the register saves and interleaves them with the body; with it the
  saves come out in the original's order (bolt 40 -> 35, and the same shape is in fx_mat_bridge's original).
- **The `draw_state_bits` if/else's v0/v1 swap takes a pin on the constant, inside each arm**:
  `if (...) { register unsigned long long mask asm("$2") = 0x40; draw_state_bits |= mask; } else { ... = ~0x40;
  draw_state_bits &= mask; }` gives `ld v1` / `addiu v0,zero,64` / `or v1,v1,v0` as the original has it (8 words in
  bolt). Declaring `mask` before the `if` or a `bits` local for the loaded value mirrored the whole block.
- **A compare against a pinned constant moves the value out of `$2`**: `register int one asm("$2") = 1;` with
  `if (++buffer[1] == one)` gives the original's `lw v1,4(s1)` / `addiu v0,zero,1` / `addiu v1,v1,1` / `bne v1,v0`
  / `sw v1,4(s1)` (5 words). `register int uses asm("$3")` fixes `owner->uses` the same way (3 words).
- **Both halves of a `pcpyld` push through `u64 lo`/`hi` locals match the original's order** (ours otherwise
  evaluated the owner half first); pinning `lo` and the packed word to `$3` gives `pcpyld v1,v1,a0`. The packet
  cursor then lands in `a0` where the original has `v0`, and pinning the following push's word to `$3` to chase it
  reorders the tail worse (35 -> 57).
- No constant or string in our C differs from the original's: the three pack factors are the original's at every
  site (0x3b808081 = 0.0039215689, 0x3b011b50 = 0.0019700117, 0x437f0001 = 255.00002, equal words in the diffs), and
  so are the tags 0x6c0103fa/0x6c0103fb/0x6c0103fc/0x6c0303fd and the 0x88000501/-16 (bolt) and -17/-23 packet
  opens.
