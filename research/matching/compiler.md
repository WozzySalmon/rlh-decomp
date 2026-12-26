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

## The assembler (found 2026-11-08)

**The game's assembler is SN Systems' `ps2eeas` 1.8.19.316** (verified), which was in `compilers/` all along,
beside the GNU `as.exe` of `ee-gcc2.95.2-273a` (`lib/gcc-lib/ee/2.95.2/ps2eeas.exe`); the match build now uses
it at `-G8` under Wine (`scripts/build.sh`), after our compiler (2.9-ee-991111) as before. The evidence:
- **The delay-slot rule:** another file's small global, gp-relative in a branch delay slot and absolute
  elsewhere: all three `ps2eeas` builds pass the test; all nine GNU assemblers fail it.
- **On the 112 files of the trial and round 1** (strict, no tolerance): 76 match against 72 with our old GNU
  assembler, and none of ours' 72 is lost. The four it adds are the differences the helpers reported: the
  partner-register `mtc1` nop (`menu_model_matrix_init`), the `mfc1` nops (`sound_set_master`,
  `sound_set_master_db`) and the 64-bit constant (`formation_limit_speed`). The later `ps2eeas` builds (in
  `ee-gcc2.95.3-114` and `-136`) score 75: they lose `formation_limit_speed`'s constant and
  `crt_run_global_ctors`.
- **It is a one-pass assembler:** it uses the gp-relative form for a symbol only when it already knows it as
  small data. The original initialised its own small globals (77 of the 78 `OWN` addresses are in `.sdata`, 1 in
  `.sbss`), so GCC wrote their definitions before the code. So the match build's `OWN(address, declaration)` is
  an initialised static (`include/rlh.h`). Our compiler's `-mmips-as`, which also puts data first, is not it: it
  moves the `.extern` lines up too (every small extern then gp-relative) and changes how addresses are built.
- `match_check.py` no longer tolerates any nop. All 76 matches have every address checked; 36 don't match.

The nine GNU assemblers tried first, for the record (all fail the delay-slot rule):

| Assembler | From | Partner nop | `c.cond` nop | 112 files, strict |
|---|---|---|---|---|
| 2.9-ee-991111 (the normal build's) | `compilers/ee-gcc2.9-991111` | wrong | right | 72 |
| 2.9-ee-991111 (another build) | `compilers/ee-gcc2.9-991111-01` | right | wrong | not run |
| 2.10-ee-001003-1 | `compilers/ee-gcc2.96` | right | wrong | not run |
| 2.9-ee-990721 | decomp.me `ee-gcc2.9-990721` | wrong | wrong | not run |
| 2.9-ee-991111 (other builds) | decomp.me `ee-gcc2.9-991111-01-dtls13010`, `ee-gcc2.9-991111a` | right | right | 71 |
| 2.9-ee-991111b (Windows) | decomp.me `ee-gcc2.9-991111.tar.gz`, `compilers/ee-gcc2.95.*` (`as.exe`) | right | right | 71 |
| 2.12-ee-030926, 2.12-ee-040921 | decomp.me `ee-gcc3.2-*` | right | wrong | not run |

**Round 1's workarounds are undone** (2026-11-08): the six second names are gone, and 35 `OWN`s of globals the
functions reach gp-relative only in delay slots are plain `AT` externs (three more were the file's own after
all: reached as `addiu r,gp,N`, which marks one too). 77 of the 112 files match (`screen41_input` gained). `as_probe.py ASSEMBLER` scores any assembler on the run's files.
