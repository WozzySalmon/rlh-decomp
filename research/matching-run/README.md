# The matching run (from 2026-11-08)

The owner's decision (2026-11-08, `AGENTS.md`): the game functions the replays never reach are written to match
the original byte for byte, checked by `scripts/match_check.py`; one that doesn't match in its time box is kept,
marked unchecked. Sonnet helpers in rounds of five, one batch each, as in the helpers' run (`research/helpers.md`).

- `batches.tsv`: the work list, 1144 functions in 63 batches (`make_batches.py`: unreached, no C yet, neighbours
  together, at most 25 functions or 6 KB, the port's cited ones first).
- `brief.md`: what each helper is given.
- `results/BB.md`: each batch's verdicts, header changes and lessons, by its helper.

## The lead, after each round

1. `match_check.py` on every file whose header says MATCH (all rounds so far): all must still match, since a
   helper may switch a global between `AT` and `AT_ABS`.
2. `linkhash.py` before and after the round: every older file hashes the same (headers only grew).
3. Each address has one name: the headers' `AT`/`AT_ABS` and the files' `OWN`.
4. Commits: the round's headers, then one commit per function with its verdict; push.

## Rounds

**Round 1 (2026-11-08), batches 01-05: 67 of 106 match** (01: 9 of 20, 02: 14 of 25, 03: 21 of 24, 04: 17 of 25,
05: 6 of 12); every file builds and links, no older file's code changed (`linkhash.py`, all 1401), and the 73
matched files so far all still match. Helpers' reports: `results/01.md` to `05.md`.

**Then paused (the owner, 2026-11-08) to find the game's assembler.** Round 1 showed it differs from all three
we have in more than the partner-register nop (verified over the whole game's code, 2026-11-08):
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

## The assembler search (2026-11-08)

None of the nine EE GNU assemblers we could get is the game's (verified with the trial's two probe functions,
`as_probe.py` on the 112 files of the trial and round 1, and its delay-slot test):

| Assembler | From | Partner nop (`creature_weapon_offset`) | `c.cond` nop (`actor_walk_until_distance`) | 112 files, strict | Delay slot |
|---|---|---|---|---|---|
| 2.9-ee-991111 (`build.sh`'s) | `compilers/ee-gcc2.9-991111` | wrong | right | 72 | fails |
| 2.9-ee-991111 (another build) | `compilers/ee-gcc2.9-991111-01` | right | wrong | not run | fails |
| 2.10-ee-001003-1 | `compilers/ee-gcc2.96` | right | wrong | not run | fails |
| 2.9-ee-990721 | decomp.me `ee-gcc2.9-990721` | wrong | wrong | not run | fails |
| 2.9-ee-991111 (another build) | decomp.me `ee-gcc2.9-991111-01-dtls13010` | right | right | 71 | fails |
| 2.9-ee-991111 (another build) | decomp.me `ee-gcc2.9-991111a` | right | right | 71 | fails |
| 2.9-ee-991111b (Windows) | decomp.me `ee-gcc2.9-991111.tar.gz` | right | right | 71 | fails |
| 2.12-ee-030926, 2.12-ee-040921 | decomp.me `ee-gcc3.2-*` | right | wrong | not run | fails |
| (doesn't run under Wine) | decomp.me `ee-gcc3.2-030210-beta2` | - | - | - | - |

The three that get both probes right lose three of ours' matches (`ambience_init`, `gizmo_update`,
`sound_master_fade`: they drop the nop between a `c.cond` and its `bc1t`/`bc1f`, which the game keeps 2091 times
to 11) and gain two (`menu_model_matrix_init`, `sound_set_master_db`). Every GNU assembler here expands a macro
access in a delay slot to two instructions and warns; the game's has one gp-relative instruction there.

So the game's assembler is probably not a GNU one (inferred): the executable keeps its build paths
(`C:/Projects/RunLikeHell/SOURCE/...`, RenderWare 3.2 in `C:/projects/rw320/`), a Windows build, which in
2001-02 most often meant SN Systems' ProDG, whose tools had their own assembler (as on the PS1, where decomps
emulate SN's ASPSX with `maspsx`). Open. What to look for: SN Systems ProDG for PlayStation 2 of 2001-02 (its
assembler), or another Sony EE binutils build of 2000-02. Test any candidate with
`python3 research/matching-run/as_probe.py PATH/TO/as` (a `.exe` runs under Wine): the game's passes the
delay-slot test and loses none of ours' matches.
