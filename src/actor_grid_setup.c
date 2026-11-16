/* actor_grid_setup 0x1957a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * clears the grid's 0x1000 bytes of cell heads, stores the origin (x, z of the
 * box's second vector) and the largest cell offsets (box[0] - box[1], x and z, clamped to 127) (verified shape; roles inferred). */
#include "grid.h"
#include "system.h"

/* The three-component difference, inlined as the original has it: the size pointer first, the box, then the box's
 * second vector (the argument order is what schedules the prologue's register saves). */
static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void actor_grid_setup(ActorGrid *grid, RwV3d *box)
{
    RwV3d size;
    int max_x;
    int max_z;

    vec_sub(&size, box, box + 1);
    memset(grid, 0, 0x1000);
    max_x = (int)size.x;
    max_z = (int)size.z;
    grid->origin_x = (int)box[1].x;
    grid->origin_z = (int)box[1].z;
    grid->max_x = max_x < 128 ? max_x : 127;
    grid->max_z = max_z < 128 ? max_z : 127;
}
