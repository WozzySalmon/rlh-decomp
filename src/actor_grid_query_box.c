/* actor_grid_query_box 0x1959b8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * original keeps a third vector that takes each corner first and is never read, and the vector the call is given
 * is copied from it, with the half-size in a vector of its own).
 * Starts a walk over the grid cells of a
 * box (centre +- half) in `query` and returns the first non-empty cell's
 * head.
 * The original keeps a third vector on the stack that takes the same corner before each
 * call and is never read (its last store fills the call's delay slot), and the corner is
 * written into it first, then copied to the vector the call is given (verified: the frame's
 * three 16-byte slots at 0, 16 and 32 and the stores to 0/4/8 and 32/36/40). */
#include "grid.h"

Actor *actor_grid_query_box(float half, void *grid_, RwV3d *centre, void *query_)
{
    ActorGrid *grid = grid_;
    GridQuery *query = query_;
    RwV3d corner, size, save;

    size.x = half;
    size.y = half;
    size.z = half;
    save.x = centre->x - half;        /* the dead copy the original starts from */
    save.y = centre->y - half;
    save.z = centre->z - half;
    corner.x = save.x;
    corner.y = save.y;
    corner.z = save.z;
    query->row_start = actor_grid_cell(grid, &corner);
    save.x = centre->x + size.x;
    save.y = centre->y + size.y;
    save.z = centre->z + size.z;
    corner.x = save.x;
    corner.y = save.y;
    corner.z = save.z;
    query->end = actor_grid_cell(grid, &corner) + 1;
    query->cell = query->row_start;
    return actor_grid_next(grid, query);
}
