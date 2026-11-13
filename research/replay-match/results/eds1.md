# effect_depth_sort: the packet pad word (behaviour fix, tree eds1)

`src/effect_depth_sort.c` DIFFERed alone in the recheck, at scratchpad words `0x700000d8`/`0x70000198` (or
`0x700000e8`/`0x700001a8`, the pool's layout shifts by one 16-byte block): an unwritten pad word of a draw packet
holding 0 in the original and `0x003e0000` in ours.

| file | before | after | swap_check | match_check |
|---|---|---|---|---|
| src/effect_depth_sort.c | DIFFERS alone (`0x003e0000` for 0) | SAME | `--reaching`: SAME on all 391 states that reach it (600 updates) | UNCHECKED (NO MATCH 101, ours 101 words, original 105) |

## The cause

The original keeps its counter in `$t3` (its own words: `daddu t3,zero,zero` at +0x10, `addiu t3,t3,1` at +0x13c,
`daddu v0,t3,zero` before the return), so on every exit it leaves `$t3 = count`. The replays that differ here call it
with an empty effect list (`a0 = 0` at `translucent_draw_section`'s `jal` at 0x18a638), and the original returns
`$t3 = 0`; our C's counter sat in `$t2`, so on that path our function never wrote `$t3` and left the caller's stale
`0x003e0000` (the high half of a `lui` the draw had built, the `0x3e1c00` tables' page). `frontend_draw` then calls
`sprintf` (0x16ff40), whose varargs save area spills `$t2`/`$t3` into the stack at 0x21efec0..0x21efecf, and
`rw_sky2_im3d_send_tri_fan` (0x25bd88) later reads that same stack area as a partly written 16-byte block of the
packet and pushes it to the pool, so our `$t3` reached the scratchpad.

Evidence (probes kept in `build/pass2/eds1/`, all on u0016317-C0D01a):
- at the entry to 0x17d468 both machines are identical, `$t3 = 0x3e0000`; after the return the original has
  `$t3 = 0` and ours `0x3e0000` (`probe12.py`).
- the first write of `0x003e0000` into the scratchpad is `sd $t3, 0xd8($sp)` at 0x28dac4, in `sprintf`'s save area,
  reached from `frontend_draw`'s `jal sprintf`; `$t3` there is 0 on the original and `0x3e0000` on ours
  (`probe5.py`, `probe6.py`, `probe7.py`).
- the packet word is `sq $v0, 0x20($a0)` at 0x25bd88 of `rw_sky2_im3d_send_tri_fan`, from `lq $v0, 0x30($s4)` at
  0x25bd74 with `s4` = 0x21efe90, sprintf's save area again (`probe6.py`).

## What changed

`count` is pinned to `$t3` (`register int count asm("$11")` with a `/* nudge: ... */` comment), so every exit leaves
`$t3 = count` as the original's does. There is no call in this function, so the caller-saved pin is safe. Plain
shapes all leave the counter at `$t2`: declared first, last, `unsigned`, the two setup loops unrolled, `count += 1`
instead of `count++` (scratch builds in `build/pass2/eds1/var/`). `long count` does put it at `$t3` but adds a
`dsll`/`dsra` pair around every use, so the pin was kept.

Not matched: 101 words, ours 101 against the original's 105, similarity 44.7% (up from 40.6%). What is left is the
function's shape, not its result: the original builds the negated at vector by copying e+48 with a scalar loop and one
`vmulx` whose factor is a stored -1.0 (`lui at,0xbf80; mtc1; swc1`), reuses the `at` array for the result quad
(`sqc2 $vf4, 0(t2)` then `lwc1 $f0,24(sp)`), loads vf15..vf19 once per effect before the particle loop where ours
loads them per particle, and keeps `p` in `$a3`, `e` in `$t0` and the record size in `$t4`. Ours negates with `neg.s`,
keeps `res` at sp+32 and walks the lists with other registers.

## Checks

- `python3 scripts/swap_check.py --reaching src/effect_depth_sort.c`: SAME, all 391 states the coverage map saw
  reach it, 600 updates each (log: `build/pass2/eds1/reaching.log`; coverage at the end: 104 of the original's 105
  words ran, 8 of its 9 branches both ways).
- The four states the finding named, with the final file: u0015174-C0D06a, u0016317-C0D01a, u0015785-C0D06a,
  u0016010-C0D01a at 300 updates: all SAME.
- `python3 scripts/match_check.py src/effect_depth_sort.c`: NO MATCH (101 word(s) differ, ours 101 words, original
  105); the verdict line says the same, and `scripts/verdict.py --check src/effect_depth_sort.c` agrees.
- `python3 research/matching-run/gate.py self src/effect_depth_sort.c`: `self check: OK`.
- The `.orig` copy is `build/pass2/eds1/effect_depth_sort.c.orig`.

## For the lead

`src/effect_depth_sort.c` is batch r143's row in `research/replay-match/work.tsv`, and `results/r143.md` does not
exist, so a plain `gate.py check` would flag it as a changed file whose batch wrote no results (and
`restore-unfinished` would put it back). The file now carries a hand-written UNCHECKED verdict with its count, so it
is a verdict file: `gate.py check` reports it as `- -> NO MATCH` and does not need `gate.py swap` for it. This report
is `eds1.md` because the task named that file.

## Lessons

- A function that leaves a register holding the *caller's* stale value where the original computes something (here
  `$t3 = count`) can still change the scratchpad: the draw's `sprintf` spills `$a0`-`$a3`, `$t0`-`$t3` into a stack
  save area, and `rw_sky2_im3d_send_tri_fan` reads partly written packet blocks from the same stack region. If a
  packet pad word differs, look for the function's leftovers in `$t2`/`$t3` as well as `$t3`'s use as a base.
- A register pin does not have to change the C's shape: pinning a *local counter* in a function with no calls is
  enough to make every exit write the caller-saved register the original writes.
- `scripts/linkhash.py` takes the output file **first**: `linkhash.py OUT [SRC...]`. Run as
  `linkhash.py src/NAME.c | tee ...` it writes the 2597 hash lines over that source file (recovered here from
  `build/pass2/eds1/var/pinned.c`); the file's own assembly before and after the recover is identical.
