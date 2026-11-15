# Matching the replay-checked, batch rpack1

The float-quad pack group: fx_mat_bridge, bolt_node_render, static_bridge, world_material_bridge,
overlay_node_render, fx_static_node_render (fx_pipeline_node_render is another helper's). 13 `match_check.py` runs
in all (2-3 per function; every shape was screened with `cmp.py --show`, which is not counted).

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| fx_mat_bridge | NO MATCH 404 | put back (best 330) | 2 | Both float quads now match word for word, registers included: the colour quad's 13 words at +0x394 (`mul.s $f5,$f0,$f6` .. `ppacw`/`sq v0,16(a0)`) and the vector quad's at +0x410, `cmp.py --show` showing every word equal. That is r815's pin shape (values $f3/$f2/$f1/$f0, products $f5/$f4 reused, factors $f7/$f6, word $2, pair $3, second pair's statements in reverse order), plus the vector quad's `vx = vec[0]; vy = vec[1]; vz = vec[2];` source order and the empty `asm volatile("" : : "f"(vz), "f"(vx), "f"(vy), "f"(vd))` before its first `mul.s`. What is left is 330 words, all outside the two quads: the packet pushes (the cursor in `a0` where the original has `v1`/`a0` by turns, the head quad's constant build order, the three tails), and the colour quad's four `lbu`/`mtc1`/`cvt.s.w` groups, which come out 0x45,0x47,0x44,0x46 where the original has 0x44,0x46,0x45,0x47 (see Lessons: not reachable with the `mul.s` in C). Best build `build/pass2/rpack1/fxm1.c`. |
| bolt_node_render | NO MATCH 180 | put back (best 85) | 3 | Same shape, and both quads match word for word at +0x274 and +0x2f0. 180 to 85 words. Left: the prologue's register-save order, the head quads' constant build order, `draw_state_bits`' registers (`ld v0` + `or v0,v0,v1` where the original has `ld v1` + `or v1,v1,v0`), the flags byte (`sra` for `>> 5` because the file's `flags` is `int`; the original has `srl`, so it must be `unsigned int`, and its `andi 0x10` comes before `andi 0x8`), the buffer/address pushes and the use count (r815's shared "packet push" cause), plus the colour quad's four `lbu` groups. Best build `build/pass2/rpack1/bolt11.c`. |
| static_bridge | NO MATCH 387 | put back (best 400) | 2 | The pack shape alone makes this file worse: it lacks the four `OWN` lines and the `register char *shared asm("$6")` pin that batch r797 needed first, so the pack's own block lands in another register set and 400 words differ. Left as it was; r797's `build/pass2/r797/best220.c` is still the best known version of it (220). |
| world_material_bridge | NO MATCH 571 | put back (best 568) | 2 | The colour quad's 13 words are the original's instruction for instruction, but they sit 2 words early: the pushes before them are 2 words short (the function is 11 words short of the original's 591). The rest is register choice in the pushes and the tails. Best build `build/pass2/rpack1/wmb1.c`. |
| overlay_node_render | NO MATCH 600 | put back (best 591) | 2 | Same shape; the pack block's words are the original's instruction for instruction but sit 2 words early, and the 591 that remain are the prologue's save order (ours `sd s7` first, the original `lui v1,0x3d` first), a hoisted constant, and the packet pushes' registers. Best build `build/pass2/rpack1/ovl1.c`. |
| fx_static_node_render | NO MATCH 955 | put back (best 948) | 2 | Same shape; the pack block's words are the original's but sit 4 words early. The stack frame is 16 bytes too big (240 where the original has 224) and ours is 11 words short of the original's 973, so everything from the prologue on is off. Best build `build/pass2/rpack1/fxs1.c`. |

## Header changes for the lead

none

## Far off

- fx_mat_bridge: register choice: 330 words, the packet pushes' temporaries and the cursor (`a0` where the original alternates `v1`/`a0`), the head quad's constant build order, the three tails, and the colour quad's four `lbu`/`mtc1`/`cvt.s.w` groups (9 words, see Lessons).
- bolt_node_render: register choice: 85 words: the prologue's save order, the head quads' build order, `draw_state_bits`' `v0`/`v1` (and `sra` for `>> 5`: the file's `flags` should be `unsigned int`), the flags and buffer pushes, and the colour quad's four `lbu` groups.
- static_bridge: register choice: unchanged (the pack shape alone is 13 words worse without r797's `OWN` lines and `$6` pin); r797's 220 is the best known.
- world_material_bridge: register choice: 568 words; the pack is right but 2 words early, the pushes before it are 2 words short, and the function is 11 words short overall.
- overlay_node_render: register choice: 591 words; the pack block sits 2 words early, the prologue's save order and a constant hoisted out of order come before it, then the pushes.
- fx_static_node_render: stack frame: the frame is 240 where the original has 224 (16 bytes too big), the pack block sits 4 words early, and ours is 11 words short of 973.

## Lessons

- **The `mfc1` / `pexew` / `ppacw` pack works in all six files with r815's pin shape** (values $f3/$f2/$f1/$f0, the
  products $f5/$f4 reused for the second pair, the two factors $f6/$f7, the `u128` word $2 and the `unsigned int`
  pair $3, and the second pair's statements written `p4 = va * k;` before `p5 = vc * k;`). Word for word, registers
  included, at fx_mat_bridge +0x394 and +0x410 and bolt_node_render +0x274 and +0x2f0 (every word equal in
  `cmp.py --show`). In world_material_bridge the same words sit 2 early, in overlay_node_render 2 early and in
  fx_static_node_render 4 early: their pushes before the quad are that much shorter, so the block itself is right
  and only its position is off. The pins are what it needs: without them every `mul.s` result takes the register of
  the value it multiplies.
- **The vector-and-scale quad's four loads are reachable**: write `vx = vec[0]; vy = vec[1]; vz = vec[2]; vd =
  scale;` (source order x,y,z) and the loads come out z,x,y,scale as the original's do, with the scale load kept
  after the three vector loads by `__asm__ volatile("" : : "f"(vz), "f"(vx), "f"(vy), "f"(vd));` before the first
  `mul.s`. Verified: fx_mat_bridge +0x410..+0x41c and bolt_node_render +0x2f0..+0x2fc are now equal word for word.
- **The colour quad's four `lbu`/`mtc1`/`cvt.s.w` groups are not reachable from C.** The original loads and converts
  in the order 0x44, 0x46, 0x45, 0x47; ours come out 0x45, 0x47, 0x44, 0x46 (pair 1's values first, because their
  `mul.s` feeds the first asm block and so ranks higher in sched2; within a pair the second `mul.s`'s value first).
  Every legal shape I tried kept that order: the pins themselves, an empty asm keeping the four values live past the
  pack, an empty asm keeping them live at the first block, extra unused `"f"` inputs on either block, and the source
  order permuted. The order needs all four values to die at one insn, as they do when the four `mul.s` are *inside*
  the asm block: `build/pass2/rpack1/boltdiag2.c` (diagnostic only, not a proposal: the rules ban pasting `mul.s`)
  has the whole pack as one asm block with the four `mul.s` in it, and it gives the original's load order
  0x44,0x46,0x45,0x47 and its $f3/$f1/$f2/$f0 registers, which no C-level `mul.s` shape did (its interleaving is
  still one load further hoisted than the original's, ours 3 loads before the first `mtc1` against the original's 2,
  so it is not by itself a match either). With the `mul.s` in C the values' last uses are four different insns, and
  sched2 ranks them by the block they feed. That is a decision for the lead: the game's own source looks like one asm
  block for the whole pack (the products' fresh $f4/$f5 with $f6/$f7 factors, identical at all 13 pack sites in the
  game, and this load order both say so), and reproducing it would mean writing `mul.s` in asm, which the rules ban.
- The pack blocks' addresses, for the next pass: colour quad / vector quad at fx_mat_bridge +0x394/+0x410,
  bolt_node_render +0x274/+0x2f0, static_bridge +0x2e0/+0x36c, world_material_bridge +0x42c/+0x4b8,
  overlay_node_render +0x4e0/+0x56c, fx_static_node_render +0xa1c/+0xaa8.
- **`cmp.py`'s "differ in place" is not a score when the lengths differ**: it compares as many original words as ours
  has, so a function that grows 12 words can show a *higher* count while getting closer (similarity went 44% to 56%
  for world_material_bridge). `match_check.py`'s count is the score; use `cmp.py --show` for the regions.
- No constant or string in our C differs from the original's. The three pack factors are the original's in all six
  (0x3b808081 = 0.0039215689, 0x3b011b50 = 0.0019700117 in every colour quad, 0x437f0001 = 255.00002 in every
  vector quad: checked in each function's disassembly), as are the 0xfc007fff/0x7ff GS word masks (one `lui
  0xfc00` in each). The tags 0x6c0103fa/0x6c0103fb/0x6c0103fc/0x6c0303fd and the 0x88000501/-16 packet open I
  checked in fx_mat_bridge's and bolt_node_render's disassembly (and batch r797 checked static_bridge's); the other
  three files have the same packet layout.
