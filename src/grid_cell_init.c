/* grid_cell_init 0x1a9790: UNCHECKED (match_check.py: NO MATCH, 28 words differ, ours 38 words, original 34; the original returns the cell with the move in the last delay slot (the cell stays in a0, v0 is a loop counter), ours moves it to v0 first, which shifts every loop). 8 runs.
 * Static constructor of one collision grid cell (the port's notes): the member arrays' constructors were emptied and leave only counting loops
 * (a 9-count, then in one pass of an outer count two loops of 3; as anim_clip_statics_init); returns the cell (verified from the words). */
#include "grid.h"

GridCell *grid_cell_init(GridCell *cell)
{
    int i;
    int j;
    int k;
    int j2;

    for (i = 8; i != -1; i--)
        ;
    for (k = 0; k != -1; k--) {
        for (j = 2; j != -1; j--)
            ;
        for (j2 = 2; j2 != -1; j2--)
            ;
    }
    return cell;
}
