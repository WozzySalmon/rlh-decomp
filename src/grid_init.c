/* grid_init 0x1a9818: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Static constructor of the collision grid cells (the port's notes): a counting loop of 8, the one cell's constructor
 * (grid_cell_init, which the cell array's loop steps by 0x2f0 bytes), then two counting loops of 130 (emptied
 * constructors; verified from the words).
 * Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't optimised is open, likely the C++ static initialisers these were made from). */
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
    a = 129;
next_a:
    a--;
    if (a != -1)
        goto next_a;
    b = 129;
next_b:
    b--;
    if (b != -1)
        goto next_b;
}
