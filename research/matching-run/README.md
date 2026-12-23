# The matching run (from 2026-11-08)

The owner's decision (2026-11-08, `AGENTS.md`): the game functions the replays never reach are written to match
the original byte for byte, checked by `scripts/match_check.py`; one that doesn't match in its time box is kept,
marked unchecked. Sonnet helpers in rounds of five, one batch each, as in the helpers' run (`research/helpers.md`).

- `batches.tsv`: the work list, 1144 functions in 63 batches (`make_batches.py`: unreached, no C yet, neighbours
  together, at most 25 functions or 6 KB, the port's cited ones first).
- `brief.md`: what each helper is given.
- `results/BB.md`: each batch's verdicts, header changes and lessons, by its helper.

## The result (2026-11-09)

All 1144 functions were tried, in 13 rounds over two days:
- **851 match byte for byte** and are done (74% of the functions; 110 KB of their 316 KB, as the matched ones are
  small: median 76 bytes).
- **293 don't.** Each is kept in `src/`, marked UNCHECKED, with what differs on its first line and in its batch's
  `results/BB.md`. By words different: 37 are 1-5 off, 66 are 6-20, 103 are 21-100, 77 are 101-500 and 10 are over
  500 (the big ones, median 2.9 KB).
- None is NOT-C: `game_exit`, the only one, matches since round 13.
- With the matching trial's six, 857 of the 1150 files whose header names `match_check.py` match. Every file builds
  and links in both builds. No replay-checked file's code changed without a SAME from `swap_check.py --reaching`.

What it took: the game's own assembler (below); the lead's prototype fixes, since a wrong `void` return or a missing
argument was often the only thing between a file and MATCH (a helper's scratch copy showed it); `names_check.py`
(one name per address, one prototype per function, from round 7); and no `"+r"` in inline asm (round 12).

Open, for a second pass (each round's section says more):
- The 293 NO MATCH, the 37 within 5 words first, and batch 11's three big functions that got only a few runs.
- Six older files still use `"+r"` in inline asm (three replay-checked): rewrite them before one breaks.
- `names_check.py`'s 16 older two-name addresses; record groups that should each be one struct (`matanim`,
  `item_table`, `BspPolygon`, `CheatInput`/`CheatEntry`, `MovieMpeg` with `IpuRing`, `TweakerPacket`/`TweakerCommand`).
- The empty `asm volatile("")` that keeps a call from becoming a tail call, in four files.

## The second pass (from 2026-11-09)

The 293 NO MATCH functions again, closest first: `pass2/work.tsv`, 118 batches of 1 to 3 functions, by words
differing. The helpers are DeepSeek V4.1 Flash, through Pi on the owner's OpenCode Go subscription: cheap enough
to try many times, and `match_check.py` judges, so a weaker model costs only tries. Their brief is
`pass2/brief.md`. They don't edit headers: they try a declaration's change in a copy (`RLH_INCLUDE`,
`scripts/build.sh`) and propose it. The lead's checks are one command, `gate.py` (its docstring has them all):

- `snapshot` before a round; `batch NNN` is a helper's list; `self` a helper's own check.
- `check` after (every check below, about 30 s); `check --commit` commits what passed, reusing the last check's
  result when the tree hasn't changed since, and takes the next snapshot from that check. `--lead MESSAGE`
  commits the lead's own change (a header and its users, docs) as one.
- `restore-unfinished` puts back a cut-off helper's files (kept in `build/gate/unfinished/`); `swap` runs
  `swap_check.py --reaching` on replay-checked files whose code changed, and `check` then accepts a SAME;
  `propose NNN` merges a helper's proposed headers (`build/pass2/NNN/proposal/`) and sets the verdicts that moved
  (`scripts/verdict.py`).
- A HEAD moved by Markdown alone since the snapshot is only a warning.
- **Each helper in a checkout of its own (from 2026-11-10).** `tree NNN [NNN ...]`, after `snapshot`, makes
  `build/trees/NNN` for each: a git worktree at HEAD with `compilers/`, `wineprefix32/` and `.pi/`
  linked in. Its path is the helper's working directory (the brief says so), so a helper can't touch another's
  files, and whatever a tree changes is its helper's. `collect`, after the round, copies each tree's changed and
  new files and its `build/pass2/` scratch here and removes the tree: a file changed here too since the tree's
  start (two trees and one header) is merged three ways; what can't be taken (a conflict, a deleted file) is said
  and kept in `build/gate/collect/NNN/`. `drop NNN` removes a failed helper's tree, taking nothing. Then `check`
  as before. Tried with a real tree: `batch`, `self`, `match_check.py` and `swap_check.py` run in it; the scripts
  find `../RLH work`, the port and the pads' cache from the main checkout (`scripts/paths.py`, `MAIN`). In one
  checkout, ten helpers at once had turned `/dev/stdout` into a file and left a file named `-` (round 2).

**Trial (2026-11-09), batches 001-005, the 15 closest (1 or 2 words off): 8 match.** The helpers matched 5
(`rw_file_close`, `movie_frame_queue_init`, `movie_subtitle_init` by the C; `boss_message_hook` and `bfg_fire_beam`
by a `register ... asm("$2")` variable where the original's file evidently declared `actor_send_message` void,
which `light_init`'s use of its result rules out for the one prototype). Batch 003 found that `actor_play_sound`'s
parameters were declared out of the original's order: EABI gives them the same registers, so only the order of
the argument moves before a call shows it. In that order (lead, all 59 calls) `platform_lower`, `platform_raise`
and `weapon_empty_click` match; the 11 replay-checked callers whose code changed are SAME (`swap_check.py
--reaching`). Left: scheduling ties no C form moved (batches 001, 004), and the scratchpad copy loops' address
register (four functions, batches 002 and 003). Pi's context-mode package cut the helpers' long outputs; it is off
for this project (`.pi/settings.json`, not committed), and the helpers' hard rules are in `.pi/APPEND_SYSTEM.md`.

**Round 1 of the full run (2026-11-09), batches 006-015: 18 of 30 match, 4 closer.** The lead's header changes,
from the helpers' proposals: `text_layout` takes its scale last (five screens had matched only through a float-last
cast; 77 calls reordered; `screen07_draw` 61 to 55 words, `screen39_draw` 50 to 48); `matanim_stream_offset` is
`AT_ABS` (`matanim_slot_alloc` matches, and the replay-checked `matanim_stream_read_bytes` is now byte for byte too;
`matanim_load` 21 to 7); `camera_screen_pos_to_near_far_points` returns the camera and `sceDmaSend` returns
nothing (two call-site casts gone). The six replay-checked screens whose code changed with `text_layout`: SAME
(`screen65_draw` only at `--updates 600`, as the coverage map ran: at the default 300 nothing reaches it). Pinned
registers in `hive_update`, `bfg_fire_shot` and `bfg_fire_missile`. Open: batch 008's struct for the `matanim`
record at 0x2c33f8 (`uvs` at +0x4008; `matanim_flip_entry_find_free` would match), the first pass's open
`matanim` record group.

**Round 2 (2026-11-09), batches 016-025: 8 of 27 match, 10 closer** (batch 018 was cut off by a restart and goes
again). `shield_effect_attach` takes its floats last (batch 023: `shield_update` 12 to 4 words; the far-off callee
itself drifts 120 to 122). `/dev/stdout` became a regular file while ten helpers checked at once (objcopy can replace
its output path); helpers restored it, and `match_check.py` and `cmp.py` now read objcopy's output through a file of
their own. A helper's stray output file named `-` in the repository's root was removed.

**Round 3 (2026-11-09), batch 018 again and 026-034: 9 of 30 match, 11 closer**, then two more by the lead from
the helpers' proposals: `MatanimRecord` (matanim.h), the record at 0x2c33f8 whose fields some functions reach as the
base plus a field offset in a second addiu, as a type reached by casting `matanim_stream_offset` (no global renamed;
folding the globals into it is open), matches `matanim_flip_entry_find_free` (batches 008, 027); `VerminGroup`'s two
slots are an array (`vermin_groups_clear`, batch 034; four users' field references updated, their code unchanged).
`prop_init`'s first-pass C was wrong (a branch read as an early return skipped five stores); its match fixed it.
Open, from the helpers: the `!= -1` count-down loop with its -1 made inside the loop (five static-init functions);
the card retry loop's shape (`card_mkdir`) may fit the other unmatched `card_*` functions.

**Round 4 (2026-11-09), batches 035-044: 4 of 30 match, 14 closer**, then two more by the lead from the helpers'
proposals: `actor_speed_scale_add` takes the caller's target in a1, which it never reads (batch 036: all five
callers' originals set a1 from their own point or node; `actor_walk_until_distance` matches, `actor_back_away_step`
132 to 116; the three replay-checked callers whose code changed, `actor_keep_away`, `path_step_walk` and
`path_step_run`: SAME); `sound_rpc_client` is `int[]`, so the bind loop's wait reads the client's server word at
+36, where `char[]` read byte 9, a behaviour fault (batch 042: `sound_rpc_init` matches); `memcard_sjis_ranges` is
at 0x2dda98, where the original builds the address and the file holds the three ranges (0x2db4a8 holds zeros;
batch 038). Not taken: batch 037's `extern int range_target_count AT(...)` for the macro (`shooting_range_init`
22 to 15), since it changes `range_raise_random`'s and `shooting_range_message`'s frames, which the macro keeps the
original's size (`gameplay.h`); open: the original reaches it gp-relative only in `shooting_range_init`'s delay
slot, which says another file owns it. The `*_statics_init` family's open loops (lead): a count-down loop whose -1
the original loads inside the loop is a `goto` loop, which has no loop notes, so loop.c leaves it unoptimised
(`flashes_statics_init`, `collision_statics_init`, `grid_init` match; `grid_cell_init` 11 to 4, `script_effects_statics_init`
32 to 17). Left in those two: an outer loop the original aligns to 8 bytes, as only a loop with notes is, and yet
didn't optimise. Writing them as C++ (the likely source: static initialisers) is the next thing to try, if wanted.

**Round 5 (2026-11-09), batches 045-054: 9 of 29 match, 16 closer**, then four more by the lead from the helpers'
proposals: `missile_bright_alpha` is `AT`, not `AT_ABS` (batches 047, 053: the original reads it in the assembler's
macro form; `hud_missile_models_draw` matches by the header alone, `missile_lock_lamps` and `missile_range_lamp` with
the bright level read through a volatile byte view that keeps the load in its arm; `missile_heading_lamps` 35 to
17), and `inv_combine_accept` returns `int` (batch 049; its one caller ignores it). The helpers' tools that are new
to this pass: an empty `asm volatile("" : "+m"(x))` that makes the compiler reload a byte (`screen04_input`; the
first pass has the same in many files), a volatile read that keeps loop.c from hoisting a pointer
(`sound_reap_finished_voices`), and nested `if`s with `goto`s to the case bodies where a `switch` of five or more
labels would be a jump table (`pad_wait_state_settled`).

**Round 6 (2026-11-09), batches 055-064: 4 of 30 match, 16 closer** (`mpeg_timestamp_queue_trim` 67 to 1,
`platform_step_stop` 81 to 2, `automap_load` 72 to 8, `door_init` 63 to 10); no header changes. New tools: an empty
`asm volatile("" ::: "memory")` after a void function's last call, which keeps this compiler from making it a sibling
call where the original has `jal` then `jr ra` (`movie_alloc_buffers`), and as a store-order barrier (`player_init`);
a volatile view of one read (`door_init`). The helpers found `-dg` (the global allocator's dump: each pseudo's
priority and register) and `scripts/cmp.py --show` (match_check's compare without a counted run) useful.

**Round 7 (2026-11-09), batches 065-074: 7 of 29 match, 13 closer** (`shield_effect_attach` 122 to 8,
`sway_build_spline` 120 to 16, `player_orient_to_direction` 82 to 15); no header changes. Two first-pass faults fixed
on the way: `egg_spawner_update`'s flag mask is `~0x10004` (`lui 0xfffe; ori 0xfffb`), and `sway_build_spline`
clears its found flag at the inner loop's head. An empty `do { } while (0)` before a label gives the original's
8-byte alignment nop there (`screenshot_capture_and_save`; presumably a macro's in the original).

**Round 8 (2026-11-09), batches 075-084: 0 of 20 match, 16 closer** (`screen58_input` 144 to 21, `motion_blur_draw_quad`
131 to 31, `platform_setup` 123 to 43), then one by the lead from batch 084's proposal: `automap_tri_box`'s four
counters are another file's globals, `AT` in `automap.h` instead of the file's `OWN` (154 words to MATCH). What is
left in this range is mostly register allocation and the scheduler's interleave of long store runs.

**Round 9 (2026-11-09), batches 085-094: 1 of 20 match, 14 closer** (`screen41_draw`; `bsp_insert_polygon` 176 to 48,
`debug_draw_sphere` 160 to 32); no header changes. A first-pass fault fixed: `tweaker_set_creature_stat`'s case 0..2
falls through into case 3's body (lead, verified: +0x1cc and +0x258 both branch to +0x268, case 3's code after its
first load, which the delay slots copy), so a stat 0..2 command also sets a damage factor when one is found.

**Round 10 (2026-11-09), batches 095-104: 1 of 20 match, 17 closer** (`mpps_load`; `footprint_add` 279 to 33,
`movie_subtitle_font_load` 265 to 72, `sound_iop_report_handler` 343 to 97, `boss58_phase_attack` 303 to 109); no
header changes (batch 100's `void actor_send_message` is the trial's open question: `light_init` uses the result;
batch 103's `unsigned int colour` and batch 104's `unsigned char alpha` change no count). First-pass faults fixed on
the way: `smoke_trail_emit` made its third velocity component a copy of the second (it is a third `rand_bell`),
`debug_draw_box`'s index array is 24 shorts, not 12 (the file wrote past it), `ingame_menu_text_init` read 20 slots
before filling them, and `iris_door_build_mesh` takes the uv's x from v[2].

**Round 11 (2026-11-09), batches 105-118: stopped.** All 14 helpers failed on the OpenCode Go subscription's usage
limit (`429 GoUsageLimitError`) before finishing; the six files they had begun were put back as committed (their
partial edits are in `research/lead/failed_r11/`, not taken into `src/`: no first line updated, two worse). These 17, the
largest (405 to 5014 words off), have not had a second pass.

**Round 11 again (2026-11-11), batches 105-118, after the limit reset: 1 of 17 match, 12 closer**, no header changes:
`weapon_grip_table_init` matches (572 words: a pointer local per row's offset, then y before z in every vector);
`boss_bfg_phase2` 481 to 82 (the move target's stores written y, x, z), `boss58_phase_hide` 482 to 266 (the jump
table's empty cases 4 and 5), `broken_door_make_panel` 650 to 429, `fx_pipeline_node_render` 548 to 430,
`strings_table_init` 5014 to 4549 (its 1026 stores checked to be the original's set), and seven more by 4 to 169.
A first-pass fault fixed on the way: `fx_pipeline_node_render`'s texture reference quad is
`{(ref << 32) | 0x50000000, 0}`. Open: `fx_mat_bridge` and `fx_pipeline_node_render` pack two colour quads with
`mfc1`/`pexew`/`ppacw`, which this compiler never makes from C (the original's own inline asm, presumably); the
brief bans the original's instructions as asm, so those wait for the owner. Batch 105's `player_scope_camera`
"corrections" change no behaviour (register choice, a dead store, the same address by another name).

**Where the second pass stands (2026-11-09): 935 of 1150 match**, 84 more than the first pass's 851 (the lead's
header fixes from the helpers' proposals among them), and most of the rest are closer. Batches 001-118 are done (105-118 on 2026-11-11, above). Open, beyond
those: an outer loop the original aligns yet leaves unoptimised (`grid_cell_init`, `script_effects_statics_init`;
C++ is the untried route), `missile_heading_lamps`' shared store (17), `range_target_count`'s macro against
`shooting_range_init` (22), and the near misses, 1 to 10 words off: `anim_reticle_pose`,
`mpeg_timestamp_queue_trim`, `platform_step_stop`, `grid_cell_init`, `creature_follow_path_target`,
`sound_init`, `memcard_ascii_to_sjis`, `actor_attacked_by_type`, `automap_load`, `shield_effect_attach`, `door_init`.

## The files written for the replays that match (2026-11-10)

`match_check.py` had only been run on this run's files. Over the 1,395 other files in `src/` (written for the
replays, checked by `swap_check.py`; no verdict on their first lines) it takes 21 s: **353 match as they are**,
every word and every address. A match proves every path of a function; the replays prove the paths they reach.

- Their first lines say so now (`MATCH, 2026-11-10, adopted`), written by `scripts/verdict.py --adopt` (a file
  adopts when every function it defines matches). Comments only: no built code changed (`linkhash.py`). `gate.py`
  counts them as matching files: **1288 of 1503 match**.
- An adopted file is a matching file from now on: a change must keep it matching (`gate.py`: REGRESSED), and its
  changed code no longer needs `gate.py swap`. To give one up, take the verdict out of its first line; it is
  replay-checked again.
- The 1,042 that don't match, against the coverage map of 2026-11-08: the replays run every instruction, and every
  branch both ways, of 223; of 818 only part (28,863 of their 121,817 instructions never run); one is never
  reached. Of the 818, 34 are within 5 words of a match and 121 more within 20: the cheapest to prove on every
  path, by matching.
- Two are WRONG ADDRESS with every word matching, left as they are: `anim_upper_weight` calls `anim_upper_blend`,
  which the export doesn't name (the checker can't look it up); `persist_data_size`'s read-only data differs from
  the original's at 0x3fb420 in one byte (byte 7). Open: the replays run all of that function and find it SAME.
- Not done: no matching work on the files that don't match (the owner decides).

## The lead, after each round

1. `match_check.py` on every file whose header says MATCH (all rounds so far): all must still match, since a
   helper may switch a global between `AT` and `AT_ABS`.
2. `linkhash.py` before and after the round: every older file hashes the same (headers only grew).
3. Each address has one name and each function one prototype: `names_check.py` (the headers' `AT`/`AT_ABS`, the
   export's data names and the files' `OWN`; the prototypes in `include/`). Nothing new may appear; the 16 addresses
   it lists after round 6 are older, open (two views or two guesses each, to fold one by one).
4. Commits: the round's headers, then one commit per function with its verdict; push.
5. `scripts/verdict.py --adopt src/*.c` (from 2026-11-10; about 20 s): a file with no verdict that matches now
   (a header change can make one match) gets its verdict. `gate.py check`, then those files as one commit.
6. `python3 scripts/status.py` (from 2026-11-10; about a minute): `research/status.md`, where every function
   stands, by functions and by bytes, and the work lists. Commit it with the round's notes.

## Rounds

**Round 1 (2026-11-08), batches 01-05: 67 of 106 match** (01: 9 of 20, 02: 14 of 25, 03: 21 of 24, 04: 17 of 25,
05: 6 of 12); every file builds and links, no older file's code changed (`linkhash.py`, all 1401), and the 73
matched files so far all still match. Helpers' reports: `results/01.md` to `05.md`.

**Then paused (the owner, 2026-11-08) to find the game's assembler** (found the same day: below). Round 1
showed it differs from all three we had in more than the partner-register nop (verified over the whole game's
code, 2026-11-08):
- **A global in a branch delay slot:** where GCC puts a macro access to another file's global in a delay slot,
  the game's assembler writes the one-instruction gp-relative form; elsewhere the same global is absolute. In
  all 206 (function, global) pairs reached both ways in one function, every gp-relative access is in a delay
  slot (13% of all memory accesses are). Ours expands it to two instructions and the build fails ("macro used
  after .set nomacro"), with -G0 or -G8, for each of the three assemblers; no compiler option changes it.
- **64-bit constants** (`li.d`, `dli`): expanded differently (helpers 02 and 04: a 7-word `dli` sequence in the
  game where ours loads from `.rodata`; open: the exact rule).
- **`mfc1` then a use of its register:** the game has a nop in 68 places and none in 130; ours always has one
  (open: the rule).

**Workarounds to undo once the assembler is found** (they exist only to match around the delay-slot rule):
second names for one address, `cutscene_audio_index_abs`, `journal_goals_abs`, `movie_playing_abs`,
`font_current_abs`, `sound_streams_abs`, and `black_tint_tail` (inside `black_tint`); and other files' globals
declared `OWN` because the function reaches them only in delay slots. Also three views of 0x2ef960
(`menu_load_state`, `card_list`, `brightness_menu`), which the original declared as one bigger record. The files:
`cutscene_draw_subtitle`, `ingame_menu_goals_tab_draw`, `level_world_load`, `merge_items`, `screen03_enter`, `screen03_exit`, `screen03_input`, `screen39_draw`, `screen39_input`, `screen40_draw`, `screen40_input`, `screen41_draw`, `screen41_input`, `screen58_input`, `screen59_input`, `sound_init`, `video_slider_draw`.

**Round 2 (2026-11-08), batches 06-10, the first with the game's assembler: 99 of 124 match** (06: 23 of 25,
07: 21 of 25, 08: 17 of 25, 09: 20 of 24, 10: 18 of 25), 24 NO MATCH, 1 NOT-C (`game_exit`, 06: two words
of crt0 and a libc stub after them). All 176 matched files of the trial and both rounds still match (`match_check.py`,
2026-11-08), every file builds and links, and every older file's code is unchanged (`linkhash.py`). What it changed:
- **`match_check.py`:** a function whose own words are the start of the export's range and end in an unconditional
  jump and its delay slot matches; the rest is reported, not compared (`automap_paint_vertices`,
  `automap_free_sections`, `intro_skip`: the export merged other routines into their ranges). A relocated
  `.rodata` word at the end of a region is no longer trimmed off as padding.
- **`AT` on a function's prototype is wrong** (helpers 08 and 10): in the normal build it puts the function in
  `.data`, so the file that defines it can't link. Dropped from the 32 prototypes the export names at that address.
- **0x410110** is `actor_list_pool` (the data word, `save.h`); `actor_list` is the export's function (0x1956b8,
  `pool.h`). Batch 08 had given both one name.
- Open: a few addresses are still two views of one record under two names (0x2ef960: `menu_load_state`,
  `card_list`, `brightness_menu`; 0x2e03c0: `automap_floor_table`, `automap_floors`), and some prototypes'
  return types are wrong (`movie_play`, `actor_send_message`, `actor_spawn_from_record`: called through casts).

**Round 3 (2026-11-08), batches 11-15: 87 of 110 match** (11: 5 of 14, 12: 17 of 22, 13: 17 of 24, 14: 24 of
25, 15: 24 of 25), 23 NO MATCH. All 263 matched files so far still match, every file builds and links, no older
file's code changed (`linkhash.py`, all 1740), and the only new second name is a real one over Ghidra's string
label (0x410388, `card_filler_name`). Notes:
- **Batch 11 ran out of budget, not time box,** on its three biggest: `card_scan` (7 runs of 30), `card_pad` and
  `text_draw_glyph` (about 2 each; first translations). They are worth a second pass.
- **`range_target_count`** stays the macro on 0x4111cc (`gameplay.h`): the replay-checked `shooting_range_message`
  and `range_raise_random` need it for their frame sizes, and it keeps `shooting_range_init` off (open: 15 words
  differ even without it).
- `death_banner_statics_init` is five words; the rest of its export range is `menu_model_add_material_cb`
  (0x169cb0), which the checker's merged-routine rule reports and doesn't compare.
- Three unnamed automap callbacks (0x1651c8, 0x1651d0, 0x1651d8) carry `AT` on their prototypes, which is right
  while no file defines them (the brief now says so).
- Prototypes declared `int` for functions that return nothing (the files fall off the end): `card_settings_load`,
  `npc_take_item`, `npc_state_crouch`, `npc_state_keep_away`, `sndcmd_check_disc_ready`.

**Round 4 (2026-11-08), batches 16-20: 78 of 96 match** (16: 11 of 12, 17: 13 of 17, 18: 23 of 25, 19: 14 of 17,
20: 17 of 25), 18 NO MATCH. All 341 matched files so far still match; every file builds and links. The lead's changes:
- **`menu_block`** (0x2ef960, `screen.h`): the menu screens' one working block, now one global, a union of the
  screens' views (`bytes`, `brightness`, `sound`, `controls`, `card_list`). It was five names: `menu_load_state`,
  `brightness_menu`, `card_list`, and round 4's `sound_menu` and `controls_menu`, plus `brightness_saved` for its
  word at +8. 34 files renamed; no file's code changed in either build (`linkhash.py`, `match_check.py`).
- **0x40fd10** is `scheme_picker_returned` in both files that own it (it was `screen06_skip` and `screen07_exited`).
- **`hud_scope_draw`'s second names are gone** (`scope_opaque_g`/`_b`/`_a` inside `scope_opaque_colour`, and a literal
  address for `controlled_actor`): the original reads both absolutely in places, so they are other files' globals
  here, as their headers declare them (359 words differ, against 317 with the workaround).
- `anim_upper_end_cb`'s prototype is the callback's (it was `void (void)`; the file renamed it away with a `#define`),
  and 0x19cc30 has only the export's name, `anim_frames_pose_to_keys` (`anim_clump_pose_to_keys` is gone).
- **`clip_table_last` is `AT(0x41129c)`** (batch 20: as a plain extern the normal build of `clip_table_trim` fails, the
  macro in a delay slot). It changed the normal build of the replay-checked `anim_clip_find` and `anim_clip_lookup`
  (the count is reloaded in their loops, not hoisted); `swap_check.py --reaching`: SAME, both (2026-11-08).
- Open, from the helpers: `text_layout` and `hud_lerp_colour` have their float parameter where the original's
  scheduling says it isn't (batch 16's four draw files call them through casts); `actor_speed_scale_add` takes the
  point in a1 too (batch 20; `actor_keep_away`, replay-checked, calls it with two); `message_box.fifth` is a function
  pointer declared `int`; `fn.py` prints an address 0x10000 low when the base is built with `lui` and `addu`.

**Round 5 (2026-11-08), batches 21-25: 85 of 102 match** (21: 16 of 22, 22: 7 of 10, 23: 24 of 25, 24: 17 of 20,
25: 21 of 25), 17 NO MATCH. All 426 matched files so far still match; every file builds and links; no older file's
code changed (`linkhash.py`, all 1938). The lead's changes:
- **`voice_line_alive`** had two prototypes (batch 25's `int handle` in `sound.h`, the older `void *actor` in
  `cutscene.h`), which broke three older files' builds. It has the verified one, in `sound.h` (it passes its argument
  to `sound_handle_status`); `cutscene_draw_subtitle` casts `cutscene_current_actor`, which looks like a voice handle.
- **One name each:** 0x3c1060 is `bitmap_slots`, the game's one texture table (it was also `particle_textures` and
  `journal_icon_table`); 0x40f810 is `scene_mgr_current` (it was also `struggle_manager`); `item_screen_record`
  (0x40f820) is an `int *` in `item.h` too, the type `screen42_input` shows.
- `nodes_mention_line` is `void` (`actor_update.h`): declared `int` it differed by one branch; now MATCH.
- `player_fire_shot` needed no `#define` around its includes: an `OWN` under a header's name, type and address builds.
- Open: `actions_mention_line` takes a sixth argument in t1 (its file reads the register; `trigger_use`, replay-checked,
  calls it with five); `ActiveSound` is 32 bytes in `sound.h` but its pool's stride is 24 (`sound_slot_pool`);
  `VerminGroup` probably has two {actor, extra} slots, not four fields; `WaterData` and `WaterLayer` lack fields;
  `journal_goals`' real size (batch 23: 2 bits a goal).

**Round 6 (2026-11-08), batches 26-30: 74 of 105 match** (26: 7 of 15, 27: 22 of 25, 28: 13 of 19, 29: 16 of 21,
30: 16 of 25), 31 NO MATCH. All 500 matched files so far still match; every file builds and links; no replay-checked
file's code changed (`level_load`'s normal build did, from `effect_follow_clear`'s return; it still matches). The lead's
changes:
- **`mem_layers_reset_for_level`** had two prototypes again (batch 29's `const int *` in `mem.h`, the older `int` in
  `level_data.h`), which broke 20 older files; five new files had renamed one away with a `#define`. The verified one
  stays, in `mem.h` (the function reads the sizes through it); `level_data_load` casts the header word it passes.
- **Return types:** `effect_follow_clear`, `effect_follow_reset`, `effects_init_pools` and `mpps_load` return a value
  (0; `mpps_load` 0, 3 or 4), and their prototypes say `int` now; the first two match with it.
- **One name:** 0x40fc30 is `black_tint` (it was also `quit_tint`).
- Open: `mem_find_free_block` takes a fourth argument (batch 29); `item_table`, `weapon_slots`, `ammo_reserve` and
  `weapon_class_slots` are one record the original reaches off one base (batch 28); GCC inlines a 48-byte `memcpy`
  the original calls (`mpps_load`); `PlatformData` and `MemState` hide named words in `unknown_` fields.

**Round 7 (2026-11-08), batches 31-35: 43 of 71 match** (31: 3 of 8, 32: 11 of 19, 33: 8 of 10, 34: 5 of 9, 35: 16
of 25), 28 NO MATCH: the boss, creature and player code, bigger functions. All 543 matched files so far still match;
every file builds and links; no older file's code changed; `names_check.py` lists nothing new. The lead's changes:
`ammo_homing_move`, `ammo_steer_to_target` (return `out`) and `weapon_lob_for_creature` (returns the shot) have
their return types (the callers' code is unchanged); `fn.py` shows runs of nops (`objdump -z`). Open:
- `matanim_stream_offset`, `matanim_slots`, `matanim_uvs` and `matanim_rgbs` are one record the original reaches off
  0x2c33f8 (batch 35: one record there made both find-free functions match); like batch 28's `item_table` group, a
  struct under one name, with every user's code rechecked.
- The 17 creature type records are reached through `creature_default_type_record` (batch 33) and batch 34 declared
  `npc_type_record_1` to `_11` one by one: one array would be cleaner, if the original's code allows it.
- `player_scope_camera`'s prototype is `(float fov, Actor *missile, int buttons)`, not `(float, int, int)`;
  `weapon_fire_shot`'s `void *` and `int` are an `RwV3d *` and an `Actor *`; `BurnEntry` names only its creature.

**Round 8 (2026-11-08), batches 36-40: 87 of 116 match** (36: 18 of 25, 37: 15 of 25, 38: 24 of 25, 39: 22 of 23,
40: 8 of 18), 29 NO MATCH. All 631 matched files so far still match; every file builds and links; `names_check.py`
lists nothing new. The lead's changes, each the last thing between a file and MATCH (a helper's scratch copy showed it):
- **Return types:** `sif_dma_copy_wait` (size), `movie_play` (the playback's result), `model_growth_table_clear` (0),
  `wall_list_init` (its argument), `rw_ps2all_mat_set_pipeline_id` (the node) and `dma_wait_vif1_gif_idle` return a
  value; the casts and an `asm` that read v0 are gone. Six more files match (with `world_matpipe_build`'s and
  `gs_fill_screen_colour`'s casts gone, they still do).
- **`journal_goals` is 8 bytes** (`int[2]`: 30 goals of two bits; the original reaches it as a global of 8 bytes or
  less). `journal_reset`, `journal_clear` and `screen12_cb7` match; `goal_list_draw` went from 55 words off to 9,
  `goal_fire` from 33 to 46 and `merge_items` from 121 to 132. `journal_serialize` saves 30 words from it (open).
- The normal build of two replay-checked callers changed (a store scheduled past the call): `body_collide_walls`
  (`wall_list_init`) and `gamestate4a_cb1` (`movie_play`); `swap_check.py --reaching`: SAME, both (2026-11-08); `gamestate4a_cb1`'s changed words (near +0x138, after the
  movie calls) are in a range no replay ran, so there it rests on the diff: one `lui` and one store swap places.
- Open: `movie_shutdown_hook` and `_noop` take an argument (called through casts); the card functions' retry loops
  (batch 40: the original fills the exit `bgez` delay slot with the decrement, ours uses `bgezl`); GCC's GCSE hoists
  `movie_player_loop`'s test (`-fno-gcse` gets close); `fx_static_instances` and `fx_static_count` are one object.

**Round 9 (2026-11-08), batches 41-45: 48 of 75 match** (41: 15 of 25, 42: 0 of 1, 43: 16 of 25, 44: 17 of 23, 45:
0 of 1), 27 NO MATCH. Batches 42 and 45 are one big function each, written whole and far off: `model_group_load`
(7.6 KB; GCC merges the case blocks' tails, the original's rotating registers keep them apart) and
`strings_table_init` (20 KB, 1026 table stores; the original walks table pointers in registers over a 3584-byte
frame). All 679 matched files so far still match; every file builds and links; `names_check.py` lists nothing new.
The lead's changes: `model_share_texture` (1 or 0), `anim_copy_pose` (1 or 0), `lightning_segment_hit` (0) and
`special_fx_spawn` (the actor) return values; `model_share_texture` matches with it, `lightning_segment_hit` is one
branch target off, `anim_copy_pose` six words. `vermin_state_orbit`'s normal build changed with it (replay-checked):
`swap_check.py --reaching`: SAME (2026-11-08; the changed words, +0xf4, ran). Open:
- `body_pool_take` takes the size (352) in a0 (declared without parameters; called through casts).
- `strings.h`'s six `string_table_<address>` tables are named by address until their contents are known (the
  strings come from the loaded resource).
- `ModelRecord` +0x4c, +0x58, +0x60 and `PadPort` +0x160 are written but unnamed; `model_create_mesh_clump`'s colour is
  32-bit, not the header's `unsigned long`.

**Round 10 (2026-11-08), batches 46-50: 43 of 60 match** (46: 23 of 24, 47: 11 of 13, 48: 6 of 13, 49: 2 of 8, 50:
1 of 2), 17 NO MATCH; the BFG and boss 0x58 code. All 722 matched files so far still match; every file builds and
links; no older file's code changed; `names_check.py` lists nothing new. The lead's changes: `strings_free_level`
(its loop index) and `texture_dictionary_load` (whether a dictionary is loaded) return values, and both match;
0x40f59c is `Actor *boss58_weapon` (it was `int boss58_started`: the boss's gun). Open:
- Merged routines with no file: `bfg_beam_update` (0x106218, inside `bfg_charge`'s range; real C), the light
  callback at 0x1e87f0 and `texture_reference_clamp` (0x1e0b60).
- `weapon_hitscan` returns an `Actor *` and its fifth parameter is a record pointer; `bitmap_slot_load`'s third
  parameter is the mask texture's name and its sixth the memory layer; `sections_build_initial`'s a3 is a pool.
- `bfg_fire_missile`, `_shot`, `_dart` differ only in which float register holds the forward vector's x, and
  `bfg_fire_beam` in one store's register: the same open compiler question each time.

**Round 11 (2026-11-08), batches 51-55: 34 of 64 match** (51: 1 of 5, 52: 0 of 2, 53: 3 of 13, 54: 17 of 25, 55: 13
of 19), 30 NO MATCH; the boss BFG phases and the swarm are big and far. All 756 matched files so far still match;
every file builds and links; no older file's code changed; `names_check.py` lists nothing new. The lead's changes:
`sound_set_max_stream_limit` (-1 or 0) and `rw_file_interface_plugin_register` (success) return values, and their
files' `#define` renames are gone (both match, as `rw_plugin_attach` still does); `boss_bfg_aim_at` returns `out`
(37 words off to 10) and `weapon_throw` the thrown actor. Tried and ruled out: **`-mmemcpy`** (batch 55: the
original calls `memcpy` for constant-size copies, which this option gives) breaks 40 matched files over the whole
run and matches none, so the game was not built with it; `mpps_load` and `movie_subtitle_font_load` come closer
with it but still differ (open: why the original calls `memcpy` there). Open:
- `actor_send_message` is called as a void function in `boss_bfg_phase1`/`2` (the reply read after the call) and
  as an int one in `light_init`; `boss5a_counter` holds an `Actor *`; `sndcmd_arg` takes a `short`.
- `MovieMpeg` (`movie.h`) should embed batch 55's `IpuRing` at +0x48; `RwFile` is only its length field.

**Round 12 (2026-11-08 to 09), batches 56-60: 75 of 88 match** (56: 22 of 25, 57: 4 of 6, 58: 5 of 7, 59: 23 of 25,
60: 21 of 25), 13 NO MATCH. All 832 matched files so far still match; every file builds and links; `names_check.py`
lists nothing new. The lead's changes:
- **Prototypes:** `movie_mpeg_shutdown` (1), `camera_reset_menu` (its argument), `card_delete_marked_entries` (the
  count left), `movie_frame_upload_and_draw` and `sce_dma_pack_close_tag` (a value passed on; meaning open) return
  values; `movie_state_set_stop_requested` returns nothing; `static_pipeline_init` takes the three zeros its callers
  pass; `fx_pipeline_node_instance` and `fx_pipeline_node_fill_vertices_and_weights` have their real signatures. Four
  more files match; three files' `#define` renames and two casts are gone. `rw_file_interface_restore` (round 11)
  matches since batch 57 switched `render_camera` to `AT_ABS`.
- **`"+r"` in inline asm breaks the normal build at random:** `boss_bfg_phase2`, then `boss_bfg_phase1`, stopped
  building ("impossible register constraint in asm") when header text before them changed, though their code had
  not (GCC 2.9's reload with an in-out operand). Their VU0 distance asm has a separate output now; the brief forbids
  `"+r"`. Six older files still use it and build (open: rewrite them before one breaks; three are replay-checked).
- `tweaker_process_script` is at 0x1e1350 (the export); `tweaker.h`'s comment said 0x1e1480, inside it.
- Open: `BspPolygon` is an int, three `BspVertex` and a link (batch 58); `CheatInput`/`CheatEntry` are too short
  (batch 60); `pad_check_hold` (0x410304) is the queued movie index; `MovieMpeg` embeds `IpuRing` at +0x48.

**Round 13 (2026-11-09), batches 61-63: 24 of 27 match** (61: 22 of 25, 62: 1 of 1, 63: 1 of 1), 3 NO MATCH. All
832 matched files so far still match; every file builds and links; `names_check.py` lists nothing new. The lead's
changes:
- **Prototypes:** `pool_construct` returns the pool, `motion_blur_create_raster` 1 or 0, `motion_blur_destroy_raster`
  whether there was a raster, `tweaker_process_script` 0 or -1; `game_exit` takes the exit code (and ignores it);
  `mem_find_free_block` takes a fourth argument, 0 from every caller, that it never reads (its role is open). Five
  more files match (`pool_construct`, the two raster routines, `mem_heap_realloc`, `crt_exit_run_dtors`), and the
  older `mem_layers_reset_for_level` is 26 words off (was 56). The fourth argument changed the normal build of the
  replay-checked `mem_heap_alloc_zeroed`, which now passes the 0 the original passes; `swap_check.py --reaching`:
  SAME (2026-11-09; all 29 instructions ran, the changed one with them).
- `Pool` has `align`, `element_size` and `name`, and `MotionBlur` its raster at +0x18 (batch 61's macros are gone).
- **`game_exit` matches** (`src/game_exit.c`, 2 words). Round 2 recorded it NOT-C because the export merges a libc
  stub after it; `match_check.py` has left such stubs out since round 2, and with the code as its argument it is
  plain C.
- Open: `pool_destroy`, `motion_blur_build_quad`, `motion_blur_draw_quad` (`results/61.md`). `actor_pool_set_name`'s
  range holds a second copy of `body_pool_unref` from +0x10 (no file). `mem_main_heap_free`, `pools_init_all`,
  `actor_pool_create` and the older `screen00_draw` keep the original's `jal` (not a tail call) with an empty
  `asm volatile("")` after the call. Batch 63 found that a call through a cast stops GCC's tail call too, so the
  original may have called through another prototype. `TweakerPacket` (local to `tweaker_process_script.c`) and
  `creature.h`'s `TweakerCommand` are one record.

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
