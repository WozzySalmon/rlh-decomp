# Handoff (2026-12-26)

**The decomp is finished.** Read `AGENTS.md` (the rules) and `README.md`
(setup and scripts) first; this page is where things stand.

## Where it stands

- **The whole game builds from `src/` and is the disc's file**, SHA-1 and all
  (`scripts/build_game.py`). The game's own code is ours: 954,904 of 964,424
  bytes. The rest of that range is three unmatched functions, crt0's `entry`,
  and padding and dead words that nothing can run (checked).
- **From the disc:** Sony's and RenderWare's libraries, the VU microcode, and
  the game's variables and tables.
- **Three functions don't match:** automap_material_whiten (2 instructions),
  bolt_spawn (4) and creature_chase_check (5). What was tried and why it isn't
  enough: `research/matching/open/`. The first two stay plain C by the owner's
  decision (2026-12-25).
- **One match counts as forced:** translucent_draw_section
  (`research/matching/volatile-ruling.md`).
- **The build with our C for those three too** (`--ours`, 11 instructions off
  the disc's) boots in PCSX2 from power-on and plays into the first level
  (`scripts/run_game.py`). The three themselves (the map, bolts, creatures
  chasing) haven't been reached in play.

## What could come next (the owner decides)

- Play the `--ours` build where the map opens, bolts fly and creatures chase.
- Write out the game's variables and tables in C, as the two Nicktoons decomps
  have. The build would check each.
- Better names: eight functions have a number in theirs
  (`actor_query_set_field_28`), which the port uses too, and structures still
  have fields nobody has worked out (`unknown_...`, each marked).

## The owner

Mr.Bigg (GitHub WozzySalmon), Pacific time. A hobbyist game developer.

- **Plain language, game effect first.** Short answers, honest, mistakes
  included. When they must choose, give a few clear options with a
  recommendation.
- **"hold on" or "stop" means stop now**: no more tool calls; say what
  state things are in. A question wants an answer, not action.
- **They decide when big work starts.** Once they've asked for it, do it in
  one sweep.
- Questions wait for the end of a piece of work, each with a recommendation.

## How it went

| When | What |
|---|---|
| 2026-11-05 | A feasibility study finds the compiler family (`research/feasibility.md`) |
| 2026-11-06 | The repository starts, for C that behaves the same; the replay checker |
| 2026-11-08 | The game's assembler is found; functions no replay reaches are matched byte for byte |
| 2026-11-13 | Every function has C. The goal becomes matching all of them |
| 2026-11-18 | 2,566 functions match; the first clean-up |
| 2026-12-24 | The game's real compiler is found: SN Systems' build |
| 2026-12-25 | 2,692 are proven, three left; the last unnamed fields; tricks 34 down to 18 |
| 2026-12-26 | The whole game builds as the disc's file; tricks down to 1; the final clean-up |

**Everything from the matching work is in the git tag `before-cleanup`:** the
batches' results, briefs, attempts, scripts and the old diary of this file.
`git show before-cleanup:HANDOFF.md` prints one; `git checkout before-cleanup
-- research/lead` brings a folder back.

**The write-up** (what worked, what didn't, the hard functions, how the game is built) is in the vault:
`../../decomp-vault/Games/Run-Like-Hell/`.

## Backups

- What no git repository holds is copied to NasPool every night, under
  `/mnt/nas/backups/` (pi's `/usr/local/sbin/rlh-work-backup`): `../RLH work`,
  the Ghidra projects and the port's `local-reference/`.
- `../RLH work/decomp-build-leftovers-2026-12-26.tar.xz` holds what was in
  `build/` before the clean-up: old attempts and tool output, 64,417 files.
