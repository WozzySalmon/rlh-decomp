/* grid_cell_init 0x1a9790: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 36 words, original 34; only the third counting loop differs: the original loads its -1 limit inside the loop body and ours hoists the load out, which also shifts that loop by two words; the first two loops, the shared limit and the return are word for word). Static constructor of one collision grid cell (the port's notes): the member arrays' constructors were emptied and leave only counting loops (a 9-count, then in one pass of an outer count two loops of 3; as anim_clip_statics_init); returns the cell (verified from the words).
 * The cell is pinned to a0 (its incoming register) and returned through that copy: the original returns it with the move in jr's delay slot while v0 is a loop counter, which a plain `return cell` does not give (it moves the cell into v0 at the top). The pin writes no instruction. One `lim` variable is the limit of all three loops; that is what keeps the outer loop's -1 from being hoisted into a register of its own (a -1 literal per loop is hoisted out). */
#include "grid.h"

GridCell *grid_cell_init(GridCell *cell)
{
    int i, j, k, lim;
    register GridCell *c asm("$4");
    c = cell;
    for (i = 8; i != -1; i--)
        ;
    lim = -1;
    for (k = 0; k != lim; k--) {
        lim = -1;
        for (j = 2; j != lim; j--)
            ;
        for (lim = 2; lim != -1; lim--)
            ;
    }
    return c;
}
