/* actor_grid_query_box 0x1959b8: starts a walk over the grid cells of a
 * box (centre +- half) in `query` and returns the first non-empty cell's
 * head. */
#include "grid.h"

Actor *actor_grid_query_box(float half, void *grid_, RwV3d *centre, void *query_)
{
    ActorGrid *grid = grid_;
    GridQuery *query = query_;
    RwV3d corner;

    corner.x = centre->x - half;
    corner.y = centre->y - half;
    corner.z = centre->z - half;
    query->row_start = actor_grid_cell(grid, &corner);
    corner.x = centre->x + half;
    corner.y = centre->y + half;
    corner.z = centre->z + half;
    query->end = actor_grid_cell(grid, &corner) + 1;
    query->cell = query->row_start;
    return actor_grid_next(grid, query);
}
