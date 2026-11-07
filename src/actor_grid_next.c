/* actor_grid_next 0x195aa0: the head of the next non-empty cell of a box
 * walk (rows of 32 cells), or 0 when the walk is done. */
#include "grid.h"

Actor *actor_grid_next(void *grid_, void *query_)
{
    ActorGrid *grid = grid_;
    GridQuery *query = query_;
    int end = query->end;
    int cell = query->cell;
    int row_start, row_end;
    Actor *head;

    if (!(cell < end))
        return 0;
    for (;;) {
        row_start = query->row_start;
        row_end = end;
        if (row_start < row_end) {
            do {
                row_end -= 0x20;
            } while (row_start < row_end);
        }
        row_end += 0x20;
        while (cell < row_end) {
            head = grid->cells[cell];
            cell++;
            if (head) {
                query->cell = cell;
                return head;
            }
        }
        cell = row_start + 0x20;
        query->row_start = cell;
        query->cell = cell;
        if (!(cell < end))
            return 0;
    }
}
