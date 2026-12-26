# Notes

| Path | What |
|---|---|
| `status.md` | Where every function stands, in numbers (`scripts/status.py` writes it) |
| `status-notes.tsv` | The export's functions that have no file of their own, and where they are |
| `game-layout.tsv` | Where each file's own strings, constants and tables go in the game (`scripts/build_game.py --layout` writes it) |
| `coverage-map.md`, `.tsv` | What the savestate replays reach of each function (`scripts/coverage_map.py` writes them; the checks read the `.tsv` for each function's length) |
| `inputs/` | Made-up inputs for branches the replays miss (`scripts/swap_check.py`) |
| `hidden-functions.md` | Routines the Ghidra export folds into another function |
| `ghidra-boundaries.txt` | A function whose boundary Ghidra has wrong |
| `weapon-lock-on-garbage.md` | The original reads stack it never wrote |
| `gaps_code.json` | Dead code between functions (the port's `docs/research/match-checks.md` names it) |
| `feasibility.md` | The study that found the compiler family, 2026-11-05 |
| `matching/compiler.md` | The game's compiler and assembler, and how they were found |
| `matching/how-to-match.md` | How a function was matched, and what this compiler does with C |
| `matching/plain-c.md` | What took compiler tricks out of the code |
| `matching/volatile-ruling.md` | GPT-6.3 Astra's ruling on the last 18 `volatile`s |
| `matching/naming.md` | How the structures' fields got their names |
| `matching/open/` | The three functions that don't match: what was tried, and versions that match only with a trick |

The notes in `matching/` were written while the work went on. A path in them
that isn't here (`build/...`, `research/lead/...`, `gate.py`) is in the git tag
`before-cleanup`, or is gone.
