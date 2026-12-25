# The game's compiler: SN Systems' build of EE GCC 2.9-ee-991111 (found 2026-12-24)

- **What it is (verified: its strings, its output):** `cc1.exe` / `cc1plus.exe`, version `2.9-ee-991111b/r4`, SN
  Systems' Windows build, from decomp.me's `ee-gcc2.9-991111.tar.gz` (beside `Ps2EeAs.exe`). Sony's own build of the
  same version (`ee-gcc2.9-991111.tar.xz`, Linux), used for every match before this date, is nearly the same compiler.
- **The proof (verified):** over all 2,695 files, Sony's build matched 2,667 functions and SN's 2,667: 2,664 the same;
  SN's gained `effect_instance_alloc`, `emitter_run_init` and `fx_bsp_draw_back_to_front` with no change to their C; and
  the three it lost held a workaround for Sony's build (57 dummy locals, an invented helper, two dummy `= 0`) and match
  in plainer C once it is taken out (`automap_persist_save`, `player_serialize`, `body_collide_walls`).
- **How it was found:** four unfinished functions (automap_paint, goal_list_draw, goal_fire, two actions of
  script_run_actions) all came out right with `1 << (n % 32)` but for a stack frame 16 to 48 bytes too big. With Sony's
  build, dropping the `% 32` leaves a `(use (reg))` whose register gets a stack slot; SN's build gives it none.

## Where the two differ (seen so far)

- **A register nothing sets** (left by a `% 32` in a shift count): Sony's gives it a stack slot, SN's doesn't.
- **A 128-bit zero** (emitter_run_init, effect_instance_alloc): the register pair differs.
- **The order of stack slots of saved addresses** (gcse's hash table): the hash values differ, so a file that got its
  slots right through a dummy statement, a helper or a count of locals has to be tried again without.
- Everything else tried is the same: scheduling, register order, addresses, the assembler.

## What to do with older findings

- A lesson about spelling still holds: 2,664 matches came out the same.
- "The words are right but the slots are swapped", "exact only with a statement that does nothing" and every
  *forced* match are worth trying again in the plainest C.
