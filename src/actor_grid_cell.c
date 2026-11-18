/* actor_grid_cell 0x195b40: byte for byte the original's (match_check.py: MATCH, 2026-11-16, both clamps are the
 * original's shapes: x as an if on x >= 0 whose else is the x = 0 arm (so the branch goes over the clamp), z as
 * one nested conditional expression, and the two shifts in place).
 * The grid cell of a position: integer x and z
 * relative to the origin, clamped to the grid's limits, in 4-unit cells
 * 32 to a row. */
#include "grid.h"

int actor_grid_cell(ActorGrid *grid, RwV3d *position)
{
    int x = (int)position->x;
    int z = (int)position->z;

    x -= grid->origin_x;
    z -= grid->origin_z;
    if (x >= 0) {
        if (grid->max_x < x)
            x = grid->max_x;
    } else {
        x = 0;
    }
    z = (z < 0) ? 0 : (grid->max_z < z ? grid->max_z : z);
    z >>= 2;
    x >>= 2;
    return (z << 5) + x;
}
