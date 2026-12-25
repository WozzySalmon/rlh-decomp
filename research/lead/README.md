# The lead's notes

Notes, near-miss start files and helper scripts for the matching work. **They live here, in git, on purpose.**
They used to be in `build/`, which git ignores, and were lost when that folder was deleted (found 2026-12-23).
Never keep a note, or a best attempt you want again, only in `build/`: put it here and commit it.

| Path | What |
|---|---|
| `later.txt` | The backlog: near misses with their start files, causes shared by several functions, held proposals, loose ends, open owner questions |
| `cleanup_brief.md`, `collect_clean.sh` | The clean-up pass's brief for helpers, and the script that collects a batch |
| `remote.sh` | Runs a helper's batch on think or lap-boi |
| `nearstart/`, `nearstart2/` | The closest attempt at a function, to start from (`NAME.c`) |
| `variants/` | Tries many versions of a function at once (`tryv.py`'s docstring; `al.py` ranks by the aligned count), a sweep over every unmatched one (`auto.py`), the original's instructions with names (`dis.py NAME`), and the compiler's stack slots (`slots.py`) |
| `variants/` (2026-12-24) | `opt2.py` climbs over option lists for many places at once, `ws.py` sweeps one or two of them, `ta.py` ranks by one range of instructions, `pk.py` has the option lists the packet writers share, `rtl.sh` + `gr.py` + `sp.py` show the compiler's own register order and reloads, `cl2.py` + `fmt.py` tidy a found version, `own.py` lands one with its own description and `near2.py` keeps a closer one |
| `variants/`, comparing (2026-12-24) | `sbf.py NAME FILE [LO HI]` prints a function beside the original's with every address filled in (`rel.py` does the work), `ru.py` + `sbs.py` do it by the cases of a switch, `bbd.py` / `win.py` print a compiler dump's instructions one per line, `slog.py` the scheduler's choices, `fs.py` scores from the compiler's text alone |
| `variants/`, with the game's compiler (2026-12-24) | `gs.py` searches at random with the mechanisms seen in the original (checks that leave no code, a stretch written in both arms of an `if`, other orders), `redo.py` compiles every saved version again, `gh.py` every committed one, `boolsw.py` makes each `int` a `bool` in turn, `perm.py` tries statement orders, `sv.py MODULE TAG` shows a version's differences, `ld.py` lands one with its description, `rets.py` flips what each callee returns, `twov.py` keeps each variable in a second one, `pdiff.py` shows what a permuter try changed, `dmp.sh` dumps the compiler's passes, `orph.py` lists strings nothing points at, `rankall.py` ranks what is left |
| `variants/`, for one big function (2026-12-24) | Made for camera_track, which they still name: `ctseg.py FILE [CLASS]` counts the differences in shape by part, `xd.py [START END]` lists the exact ones, `od.py FILE START END` prints ours, `sw.py` / `sx.py MODULE` try a dictionary of texts and rank them by shape or exactly, `vv.py` / `ap.py` write one out or keep it, `hsm.py` scores a small body on its own in milliseconds, `shp2.py NAME FILE` compares shapes for any function, `dp.py` prints a compiler pass round a call, `indent_c.py` indents what is left |
| `variants/`, small tools (2026-12-24) | `argo.py NAME[=FILE]` declares each called function's float arguments in every other place, `argd.py` the function's own; `mergev.py` makes two locals one; `clm.py` anneals over any state (statement orders, enumerated fields); `cmpn.py` / `cmps.py NAME FILE` print the original beside ours, exactly or by shape |
| `variants/`, the compiler's listing (2026-12-25) | `svb.sh FILE 1\|2 [BLOCK]` prints the scheduler's reasoning for a block, `schedblk.py DUMP TEXT` for the block holding a text, `flowv.py DUMP FROM TO` a dump one instruction a line, `ghost.py` and `ghost2.py` the instructions that print nothing, `regn.py` counts differences in one stretch, `rv.py` declares called functions as returning a value, `check.sh` checks every file and runs every test at once, `land.sh "MESSAGE" FILE...` does that, then commits and pushes. `try_cc43`, `try_bd53`, `try_ms37`, `try_sh34`: searches that found nothing |
| `variants/try_*.py` (2026-12-24) | Searches that found nothing, so they needn't be run again as they are: `try_pn` (broken_door_make_panel, statement orders), `try_iq` (inv_quick_slots_draw), `try_cf1`, `try_cf4`, `try_cf7` (capture_copy_framebuffer: the texture words, the loops, the packet macros), `try_bs5` (bolt_spawn: 3,900 natural texts) |
| `cleanup/` | The clean-up of 2026-12-25: scripts that find rough edges and try simpler C, and what took 16 functions out of the forced list |
| `naming/` | Scripts for the struct fields still without a name: where each is used, stale names in comments, sizes before and after (2026-12-25) |
| `astra/` | GPT-6.3 Astra's reports on the last files (2026-12-25), and menu_view_init with real C++ constructors |
| `held/` | Changes held back, waiting for another function or an owner's decision |
| `keep/` | Best attempts kept from single batches (`rNNNkeep/`) |
| `failed_r11/` | Partial edits of a round that stopped on a usage limit |
| the rest | Batch lists and small one-off scripts of the runs in November 2026 |

**Old paths.** Results files in `research/` and comments in `src/` still name the old places: `build/lead/X` is
`research/lead/X` (`build/lead/rNNNkeep/` is `research/lead/keep/rNNNkeep/`), `build/nearstart2/X` is
`research/lead/nearstart2/X`, `build/held/X` is `research/lead/held/X`.

**What was recovered (2026-12-23).** From think's older copy of the project. `later.txt` was brought up to its last
version (2026-11-25, 86,271 bytes, the size logged then) by repeating the logged edits. Not recovered: most of
`build/pass2/` (2,161 of the 2,523 paths the notes cite) and all of `build/permuter/`.
