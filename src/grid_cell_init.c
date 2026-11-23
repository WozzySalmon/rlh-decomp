/* grid_cell_init 0x1a9790: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Static constructor of one collision grid cell (the port's notes): the member arrays' constructors were emptied
 * and leave only counting loops (a 9-count, then in one pass of an outer count two loops of 3; as
 * anim_clip_statics_init). Returns the cell (verified from the words).
 * The cell goes in a copy and comes back through it: the original does that move in jr's delay slot while v0 still
 * holds a counter (verified from the words). The outer test compares against the third loop's counter, which is -1
 * there, as the original does.
 * The two `goto` loops stay for the match: a `do` or `for` loop gets loop notes, and loop.c then hoists its -1
 * into the preheader, where the original loads it inside the loop. The outer loop as a `do` changes 24 words.
 * The DEBUG_STUB() (an empty `do { } while (0)`) in the first loop is not nothing: it makes GCC align the outer
 * loop's head to 8 bytes, the original's nop in front of its -1. Without it 4 words differ. */
#include "grid.h"

GridCell *grid_cell_init(GridCell *cell)
{
    int i, j, k, lim;
    GridCell *c = cell;

    for (i = 8; i != -1; i--) {
        DEBUG_STUB();   /* not nothing: it aligns the outer loop's head to 8 bytes (see above) */
    }
    k = 0;
outer:
    for (j = 2; j != -1; j--)
        ;
    lim = 2;
inner:
    lim--;
    if (lim != -1)
        goto inner;
    k--;
    if (k != lim)
        goto outer;
    return c;
}
