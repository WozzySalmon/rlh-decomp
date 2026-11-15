# Matching the replay-checked, batch rbfg3

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| boss_bfg_phase3 | NO MATCH 573 | MATCH | 1 | Started from batch r841's best (21 words off, 718 = 718, all inside state 33). Three changes finished it, all in state 33: (1) `distance_slots_state33`'s `tb` pinned to `$19`, so cc1 no longer folds the else arm's `to = V(0x50)` into that pointer's value; both segment-end addresses are then built by the arm itself, `addiu s1,sp,64` then `addiu s3,sp,80`, ahead of the copies' loads (an empty asm holds them there), and the `dist < 30` branch lands after them as the original's does; (2) the mode-2 arm's last component loaded through `register float fz_ asm("$f1")` (its value lives past the mode store, so the pin is safe: no call between); (3) the mode-3 arm reads x and y into locals before its stores (`float fx_ = V(0x60)->x, fy_ = V(0x60)->y;`), which gives the original's `lwc1 $f1,96(sp)` / `lwc1 $f0,100(sp)` pair with the mode store between y and z. `match_check.py`: `MATCH (718 words, 90 addresses right)`. |

Everything was iterated with the free loop (`MATCH_BUILD=1 scripts/build.sh` + `scripts/cmp.py --show`), so one counted run in all.

## Header changes for the lead

none

## Far off

none

## Lessons

- **A `(plus (sp) N)` value shared with an earlier pointer changes where the else arm's address lands.** The else arm's
  `to = V(0x50)` (sp+80) was folded into the distance helper's `tb = t + 4` (also sp+80): cc1 then re-materialised that
  value *before the else arm's label* (so the test's own branch skips it, as the original's does) but also before
  `from`'s own `addiu`, giving the pair in the wrong order. Pinning `tb` to `$19` (a callee-saved register, used only
  inside the distance block) stops the fold, and both pointers are built by the arm in source order. The remaining
  ~2-word diff was exactly this pair; the empty-asm barrier after the two declarations is still needed to keep the
  copies' loads below them.
- **A last store's component can need its own `$f` register for the same reason as r841's timer constant**: the
  mode-2 arm's z load lands in `$f1` in the original because its value is live across the mode store; ours reused
  `$f0`. A `register float fz_ asm("$f1")` on that one load is exact (no call between load and store).
- **Copying into `mt_->x`/`mt_->y` straight from the frame lets cc1 interleave the stores of the second copy**, so the
  mode-3 arm's loads came out one at a time. Reading x and y into two locals first reproduces the original's two
  adjacent `lwc1`s (x in `$f1`, y in `$f0`) and puts the mode store between y and z.
- The earlier r841 file's findings all held: `position_of` replaced by the `POSITION_OF`/`COPY_POS` macros, the
  `self`/`block` pins to `$16`/`$18`, the `pa` pin to `$17` in the state-33 distance, the mode-2 `q_` pin to `$4`, and
  the empty asm before the mode-2 arm's z store. Only the three changes above were added.
