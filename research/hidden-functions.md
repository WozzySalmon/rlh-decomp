# Functions with no C (found 2026-11-18)

The writing run counted the functions of the Ghidra export, so "every function has C" (2026-11-13) left out the
routines the export folds into another function's range. Most are small callbacks the game hands to RenderWare's
iterators or to a sort; the headers only gave their addresses (`AT(...)`), and no file wrote them.

`hidden-functions.tsv` lists them: the address, the name (the header's, or "(unnamed)" for code nothing in the
game calls or jumps to directly: dead code or reached through a data table), the size in words, the export
function whose range holds it and that function's file. Library routines (the soft-float `dp*`/`fp*` helpers,
RenderWare's callbacks, `RtPNGImageRead`, `realloc`) are left out: they stay as they are.

How one is written (pilot: `model_first_atomic_cb`, 0000a169): its C goes in the holding function's file, right
after that function; its header prototype takes `AT_FN(address)` (include/rlh.h) instead of `AT(address)`; then
`match_check.py` compares it word for word as part of the holding function's range, and other files' calls to it
are checked against the address. Found with `match_check.py`'s "the export's range runs N words further" lines
(MATCH files only; a non-matching holder's range is not reported, so the AT-declared names are the rest).
