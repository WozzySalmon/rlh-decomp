/* actor_grid_next 0x195aa0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the row's
 * end is found in its own local (stop), counted down from row_end, and row_end is reset at the loop's tail from a
 * saved copy of query->end (without that copy it is 23 words off); it was a forced match before, with row_end
 * pinned to $6).
 * The head of the next non-empty cell of a box walk (rows of 32 cells), or 0 when the walk is done (verified from
 * the words). */
#include "grid.h"

Actor *actor_grid_next(void *grid_, void *query_)
{
    ActorGrid *grid = grid_;
    GridQuery *query = query_;
    int cell = query->cell;
    int row_start;
    int row_end = query->end;
    int end = row_end;
    int stop;
    Actor *head;

    while (cell < row_end) {
        row_start = query->row_start;
        stop = row_end;
        while (row_start < stop)
            stop -= 0x20;
        stop += 0x20;
        for (; cell < stop; cell++) {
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
