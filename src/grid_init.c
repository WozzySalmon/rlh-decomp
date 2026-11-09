/* grid_init 0x1a9818: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 51 words, original 47; the original's two 129-counts keep their -1 limit inside the loop after the decrement, ours hoists it: ten spellings of the loops gave the same code; the rest matches). 5 runs.
 * Static constructor of the collision grid cells (the port's notes): a counting loop of 8, the one cell's constructor (grid_cell_init, which
 * the cell array's loop steps by 0x2f0 bytes), then two counting loops of 130 (emptied constructors; verified from the words). */
#include "grid.h"

void grid_init(void)
{
    int i;
    int k;
    int a;
    int b;
    GridCell *cell;

    for (i = 7; i != -1; i--)
        ;
    cell = collision_grid_cells;
    for (k = 0; k != -1; k--, cell++)
        grid_cell_init(cell);
    for (a = 129; a != -1; a--)
        ;
    for (b = 129; b != -1; b--)
        ;
}
