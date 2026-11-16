/* actor_grid_next 0x195aa0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the row's end is one
 * variable reset at the loop's tail from a saved copy of query->end, and is pinned to $6 because the allocator
 * otherwise puts the cell pointer there).
 * The head of the next non-empty cell of a box
 * walk (rows of 32 cells), or 0 when the walk is done. row_end is pinned
 * to $6: the original keeps the row's end in a2 and the cell pointer in
 * the next register (a3), and no arrangement of the C gives the
 * allocator that order (row_end's priority comes out under the
 * pointer's). */
#include "grid.h"

Actor *actor_grid_next(void *grid_, void *query_)
{
    ActorGrid *grid = grid_;
    GridQuery *query = query_;
    int cell = query->cell;
    int row_start;
    register int row_end asm("$6") = query->end;
    int end = row_end;
    Actor *head;

    while (cell < row_end) {
        row_start = query->row_start;
        while (row_start < row_end) {
            row_end -= 0x20;
        }
        row_end += 0x20;
        for (; cell < row_end; cell++) {
            head = grid->cells[cell];
            if (head) {
                query->cell = cell + 1;
                return head;
            }
        }
        query->row_start = row_start + 0x20;
        cell = row_start + 0x20;
        query->cell = cell;
        row_end = end;
    }
    return 0;
}
