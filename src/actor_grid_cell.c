/* actor_grid_cell 0x195b40: the grid cell of a position: integer x and z
 * relative to the origin, clamped to the grid's limits, in 4-unit cells
 * 32 to a row. */
#include "grid.h"

int actor_grid_cell(ActorGrid *grid, RwV3d *position)
{
    int x = (int)position->x;
    int z = (int)position->z;

    x -= grid->origin_x;
    z -= grid->origin_z;
    if (x < 0)
        x = 0;
    else if (grid->max_x < x)
        x = grid->max_x;
    if (z < 0)
        z = 0;
    else if (!(grid->max_z < z))
        ;
    else
        z = grid->max_z;
    return ((z >> 2) << 5) + (x >> 2);
}
