# Pilot: 20 functions (2026-11-06)

Twenty game functions decompiled and checked with `scripts/swap_check.py`
over every usable savestate and the owner's first recorded playthrough
(109 cases, 300 updates each). **All 20 are SAME.** Twelve are covered
completely by the replays; the other eight are SAME on every path the
replays reach, with the gaps listed below. Two hand-built inputs
(`research/inputs/`) close two of those gaps.

## The functions

| Function | Bytes | Instructions run | Branches both ways | Part |
|---|---|---|---|---|
| `actor_clip_frame` 0x192110 | 12 | 3/3 | - | animation |
| `actor_upper_clip_frame` 0x192120 | 12 | 3/3 | - | animation |
| `actor_upper_done` 0x192130 | 16 | 4/4 | - | animation |
| `actor_clip_done` 0x1920e0 | 48 | 12/12 | 1/1 | animation |
| `trigger_get` 0x192fd0 | 48 | 12/12 | 2/2 | triggers |
| `trigger_set` 0x193000 | 72 | 18/18 | 2/2 | triggers |
| `vec3_lerp` 0x1b7368 | 76 | 19/19 | - | maths |
| `vec3_distance` 0x1e1f60 | 88 | 22/22 | - | maths |
| `rand_int_range` 0x1cf6a0 | 96 | 24/24 | - | maths |
| `vec3_normalize_unguarded` 0x1e1ef8 | 100 | 25/25 | - | maths |
| `actor_start_clip` 0x192070 | 108 | 27/27 | 2/2 | animation |
| `anim_clip_lookup` 0x19de48 | 108 | 27/27 | 2/3, 3/3 with its input | animation |
| `camera_look_at` 0x1a0280 | 212 | 53/53 | - | camera |
| `trigger_update` 0x19e850 | 328 | 82/82 | 8/9, 9/9 with its input | triggers |
| `matrix_turn_y` 0x1b8ba0 | 356 | 89/89 | 1/1 | maths |
| `anim_tick` 0x195230 | 656 | 164/164 | 9/9 | sound tracks |
| `trigger_test` 0x19e2c0 | 716 | 171/179 | 23/27 | triggers |
| `anim_clip_bind` 0x19be90 | 736 | 172/184 | 15/18 | animation |
| `body_collide_walls` 0x1a63b0 | 1700 | 390/425 | 12/19 | collision |
| `anim_update` 0x1c0ad8 | 1764 | 408/441 | 25/36 | animation |

Shared structures went into `include/`: `actor.h` (the actor, an actor
query), `anim.h` (the animation record, clip records and registry, model
groups), `trigger.h` (the trigger record and flags), `camera.h`,
`sound.h` (the clip sound tracks), `body.h` (the collision body, the wall
list), `maths.h` (VU0 square root and distance) and `system.h` (library
names). Their offsets are the port's (`docs/research/`), labelled
verified, inferred or open.

## Time

Measured on the wall clock, with the checks running in the background
while the next functions were written.

| | Time |
|---|---|
| Writing (reading the code, writing C, building), all 20 | **12 min** |
| Under 128 B (12 functions) | about 10 s each |
| 200 to 360 B (3) | about 45 s each |
| 650 to 740 B (3) | about 1 to 1.5 min each |
| 1.7 KB (2) | about 2 to 3 min each |
| One check, all 109 cases, alone on the machine | **2.5 to 3 min** (5 min with two at once) |
| Checking all 20, twice (the second round after the fixes below) | about 1.5 h of machine time |
| Finding and fixing what made 4 SAME functions look DIFFERS | about 20 min of work |
| A hand-built input for a missed branch (2 easy ones) | 1 to 2 min each |
| The whole pilot, start to finish | **2 h 3 min** |

**What was slow:** not the writing. The checks were (2.5 min of all 24
cores each), and two problems with the tools, now fixed (below), which
made four correct functions report DIFFERS. The runner's background jobs
also hit a 30-minute limit twice, costing re-runs.

## What the pilot found and fixed in the tools

1. **The game reads stack it never wrote** (verified).
   `sound_listener_from_camera` 0x1adb98 copies the three pad words that
   `camera_rotation` 0x1a0538 leaves unwritten into the listener's matrix.
   They hold whatever the previous deeper call left there, so any swapped
   function with a different stack frame changes them, and the check
   reported DIFFERS for `body_collide_walls`, `anim_update` and
   `trigger_test` though they were right. Fix: `swap_check.StackScrub`
   clears the dead stack below `sp` each time a checked function returns,
   on both machines alike. Correct code never reads it, so only garbage
   reads change, and they now read zeros on both sides.
2. **Small `extern` globals were miscompiled** (verified). At `-G8` the
   compiler takes a 4-byte global it doesn't define for gp-relative data
   and loads it with one instruction, sometimes in a branch delay slot.
   The assembler (`-G0`, the game's setup) expands that load to two, so
   the second instruction landed past the branch. In `anim_tick` the loop
   then compared its index with an address and ran past the list's end:
   a real DIFFERS, caused by the build, not the C. The assembler had
   warned, and `build.sh` hid the warning. Fixes: `AT(...)` now expands to
   a `.data` section attribute, so the compiler builds such a global's
   address as the game does for other files' globals; and `build.sh` now
   fails on any assembler warning.
3. **Library names.** This compiler calls the soft-float helpers
   `fptodp`, `dpcmp` and `fptoui`, which the game has as `__extendsfdf2`,
   `gcc_fp_cmp_d` (one routine for every comparison) and
   `__fixunssfsi`. `include/system.h` maps them with `AT`, which the
   checker now parses on function prototypes too.
4. **VU0 maths.** The game takes square roots and distances on VU0
   (`vsqrt`, `vsub`/`vmul`/`vaddy`/`vaddz`) and in one place inlines the
   FPU's `sqrt.s` with a NaN fallback to `sqrtf`. `maths.h` and
   `system.h` reproduce each the same way (inline assembly), so the
   rounding is the game's.
5. **Inputs for missed branches.** Synthetic cases can now set memory
   (`mem`), which a missed branch usually needs.

## What the replays don't reach

The eight with gaps, and what the missing paths are, as far as read:

- `anim_clip_lookup`: an empty clip registry (closed by
  `research/inputs/anim_clip_lookup.py`).
- `trigger_update`: a watched actor that no longer exists (closed by
  `research/inputs/trigger_update.py`).
- `trigger_test`: a trigger tested at a path point, a second required
  flag of 255, an attached actor.
- `anim_clip_bind`: starts at the loop frame or the frame counter when
  the counter is 2^31 or more (an unsigned conversion's other half; never
  in play).
- `anim_update`: frame-animated clumps with the frame limit (mode 2),
  crossfades whose counter is 2^31 or more, a negative rate.
- `body_collide_walls`: the first use of the wall list, an attached
  actor, a sweep point below the floor, the square root's NaN fallback,
  a path back through a wall (the slide kept).

## Estimate for the rest

The map counts 2,701 game functions; the handoff's "about 2,000" leaves
out the smallest stubs. For 2,000:

- **Writing:** at the pilot's mix (most are small), about 30 s each on
  average, so **15 to 20 hours** of agent time.
- **Checking one function at a time:** 2,000 x 2.5 min is **about 85 hours
  of the whole machine**. This is the bottleneck. A check's time is the
  replays, not the function, so checking 20 functions in one file at once
  costs the same 2.5 min. Batched 20 at a time, with a DIFFERS batch
  split until the culprit is found: **about 5 hours**.
- **Coverage:** the replays reach 1,092 of the 2,701 functions (40%).
  The rest need more recordings (combat, more chapters, menus) or
  hand-built inputs. Easy inputs took 1 to 2 minutes; ones that need deep
  game state will take much longer (not measured).

## Parallel Sonnet helpers

Recommendation: **yes, for small and mid-sized functions, in batches**,
once the checker runs batches. The writing is mechanical now that the
traps are in the tools (all four would have been hard for a helper to
diagnose; they are fixed for everyone). A helper would take one part of
the game (a list from the coverage map, the shared headers to extend),
write a batch, and run one batched check. Functions over about 1 KB,
DIFFERS investigations and header design stay with the lead agent. Since
the checker uses the whole machine, more than two or three helpers at
once would only queue for it.

## Batched checks (added after the pilot)

`swap_check.py` now takes several files as one batch. Measured on the
pilot's 20 files over the 109 cases:

| | Time |
|---|---|
| All 20 in one batch, SAME | 3 min 55 s |
| The same with a mistake in `vec3_lerp` (21 cases differ), found and blamed on that file alone | 4 min 12 s |

The search for the file to blame takes five rounds of halving over the
three cases that differed soonest (here at their first update, so a
second each), then one full replay of the other 19 files over the 21
differing cases. At about 4 minutes per batch of 20, 2,000 functions are
about **7 hours** of machine time.

