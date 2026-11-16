/* grid_cell_init 0x1a9790: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Static constructor of one collision grid cell (the port's notes): the member arrays' constructors were emptied and
 * leave only counting loops (a 9-count, then in one pass of an outer count two loops of 3; as anim_clip_statics_init);
 * returns the cell (verified from the words).
 * The cell is pinned to a0 (its incoming register) and returned through that copy: the original returns it with the
 * move in jr's delay slot while v0 is a loop counter, which a plain `return cell` does not give (it moves the cell into
 * v0 at the top). The pin writes no instruction. The outer test compares with the third loop's counter, which is -1
 * there, as the original does. Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't optimised is open, likely the C++ static initialisers these were made from). */
#include "grid.h"

GridCell *grid_cell_init(GridCell *cell)
{
    int i, j, k, lim;
    register GridCell *c asm("$4");
    c = cell;
    for (i = 8; i != -1; i--) {
        do { } while (0);   /* nothing, and yet it gives the outer loop the original's 8-byte alignment with its -1
                               still inside (decomp-permuter, 2026-11-10) */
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
