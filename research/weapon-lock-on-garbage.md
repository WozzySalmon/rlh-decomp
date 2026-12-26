# pair1: actor_segment_query.c + actor_send_message.c differ together

## Root cause

Neither file is wrong. The difference is an **uninitialised stack read in the
original `weapon_lock_on`** (0x146ad8), on the path where a shot hits water and
`water_segment_test` returns 0. The game then builds a spark burst from a
`q` vector it never wrote. That leftover holds a stack *address* used as a
float; the address differs between the two machines by our functions' frame
size, and the spark velocities (particles 123 to 125) come out a few bits
apart.

`src/weapon_lock_on.c` models the original faithfully: `q` is assigned only
inside `if (water_segment_test(...))` and used after. The C shape is right, so
the fix belongs in the checker's stack scrub, not in `src/` or `include/`.

## Evidence (state playthrough-20261107-055957/u0199004-C5D02b, update 22)

The difference is `spark_particles+0x1720`, `+0x1750`, `+0x1780`. `SparkParticle`
is 0x30 bytes, `velocity` at +0x10, so these are `velocity.x` (and `.y`, `.z`
where written) of particles 123, 124 and 125.

The original's code, `weapon_lock_on` 0x146b00-0x146e70:

```
146c24  move a2,sp             ; &p
146c28  jal  0x1e6bc0          ; water_segment_test(hit, from, &p, &r)
146c2c  move a3,s1             ; &r (delay slot)
146c30  beqz v0,0x146cf4       ; returns 0 here -> skips the q set-up
...
146c44  jal  0x192970          ; path_point_position(actor->attach)
146c4c  lwc1 $f1,32(v0)        ; forward row
146c5c  swc1 $f1,64(sp)        ; <- q store, never reached
146c88  swc1 $f0,32(sp)        ; <- q.x store, never reached (32(sp) = q)
...
146df8  lwc1 $f2,32(sp)        ; r = -q, reading q anyway
146e64  addiu t0,sp,32         ; incoming = &q
146e68  jal  0x1c43f0          ; impact_sparks(&p, 3, 8, 0, &q, &r, 0, 2.0f, 4.905f)
```

A trace of both machines at that call in update 22 (build/pair1/trace_forward.py)
shows `v0 = 0` at 0x146c30, the branch at 0x146c30 taken to 0x146cf4, and the
store at 0x146c5c never executed. At 0x146e68:

| | original | swapped |
|---|---|---|
| `sp` in `weapon_lock_on` | 0x21efa00 | 0x21efa30 |
| `q` (at sp+0x20), all three words | `021efb00 00000000 00000000` | `021efb30 00000000 00000000` |
| `r` = -q | `821efb00 80000000 80000000` | `821efb30 80000000 80000000` |

`0x021efb00` is a stack address (here sp+0x100), i.e. a leftover saved pointer,
read as the float 1.16800402e-37 (0x021efb30 gives 1.168009e-37). The 0x30 is
exactly the frame-size difference of our `actor_send_message`
(0x30 smaller: trace of the same update shows sp 0x21efea0 original,
0x21efed0 swapped at its entry), which shifts every deeper frame in the chain
and so the pointers left there.

The position and the other spark arguments are bit-identical; only the two
garbage vectors differ, and `impact_sparks`' reflection/`unit_vector` maths
carries the difference into the three particles' velocity low bits
(for example 0xBFB35B73 becomes 0xBFB35BA9, 0xC04A63BD becomes 0xC04A63FA).

Why only together:

* `actor_segment_query.c` alone: the update-22 chain reaches
  `weapon_lock_on` with the same sp on both machines (0x21efa00) and `q` is
  `021efb00 0 0` on both, so nothing differs.
* `actor_send_message.c` alone: sp and `q.x` do differ (0x21efb00 against
  0x21efb30), but the leftover at that slot is `(ptr, 0, 172.469818)` there, and
  the tiny change in x does not survive into the velocity bits, so the RAM
  stays equal.
* Together, the earlier chain leaves `q = (ptr, 0, 0)` and the same x
  difference does reach the velocities.

Two controls:

* `SWAP_DRAW=0` makes the pair SAME for 120 updates, and swapping the two files'
  order on the command line (`src/actor_send_message.c src/actor_segment_query.c`,
  so the code addresses change) still DIFFERS with the same six words. The
  difference follows the call chain and its frame layout, not code placement.
* `actor_segment_query` and `actor_send_message` are both SAME alone on this
  state at 120 updates (the unfixed checker), and so are they with the fix
  below.
* The second of the report's replays, u0143268-C3D10a at update 78, shows the
  same call: `sp` 0x21efa00 against 0x21efa30, `q` `021efb00 0 0` against
  `021efb30 0 0`, `impact_sparks(&p, 3, 8, 0, &q, &r, 0, 2.0, 4.905)`.

## Proposed fix

Add `weapon_lock_on` to the checker's known garbage readers, in
`scripts/swap_check.py`:

```python
GARBAGE_READERS = {
    0x146AD8: "weapon_lock_on",               # reads q at sp+0x20 unwritten when water_segment_test
                                              # fails (0x146c30 -> 0x146cf4 skips 0x146c5c/0x146c88;
                                              # verified 2026-11-12, spark_particles+0x1720 and up)
    0x1ADB98: "sound_listener_from_camera",
    0x147D60: "weapon_eject_shell",
    0x1908B8: "actor_joint_world_position",
}
```

That clears the dead stack at its entry on both machines, the same remedy the
three entries there already use. The entry hook fires before the prologue, so
the clear covers the whole new frame including `q` at sp+0x20: with the entry
added, `q` is `00000000 00000000 00000000` on both machines at 0x146e68
(checked with build/pair1/trace_forward_fixed.py), so it cannot follow our
frame sizes. The docstring of `GARBAGE_READERS` describes exactly this case.

Verified with `build/pair1/swap_fixed.py`, which imports `scripts/swap_check.py`
and adds that one entry (nothing in `scripts/`, `src/` or `include/` was
edited), the pair, 120 updates each:

* the three replays from the report: `u0199004-C5D02b`, `u0082620-C2D05a`,
  `u0143268-C3D10a`: all `same`, verdict SAME
* `actor_segment_query.c` alone and `actor_send_message.c` alone on
  u0199004-C5D02b: SAME
* ten more states: playthrough-20261107-044514 u0066178-C2D03a,
  u0071490-C2D05a, u0077553-C2D05a, u0088634-C2D06b, u0093824-C2D06b and
  playthrough-20261107-055957 u0156397-C3D19a, u0163700-C3D19a,
  u0170123-C3D19a, u0177841-C5D03c, u0191139-C5D02b: all `same`, verdict SAME

Reproduce the fix's check with:

```
python3 build/pair1/swap_fixed.py --no-split --jobs 1 --updates 120 \
  --state playthrough-20261107-055957/u0199004-C5D02b \
  src/actor_segment_query.c src/actor_send_message.c
```

## Notes

* `build/pair1/trace_stores.py` watches all 66k store instructions to find the
  first differing store in one update and takes 2.75 hours per update; use the
  entry-point traces (trace_sparks.py, trace_forward.py) instead, they take
  seconds.
* The six differing words (three ranges) are the only compared difference; the
  scratchpad and the DMA log agree, so nothing else rides on this path.
