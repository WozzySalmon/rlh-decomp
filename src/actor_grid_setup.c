/* actor_grid_setup 0x1957a0: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 47 words, original 47; same instructions, but the original schedules the three loads and subtractions of the box difference in another order and saves s1 before s0). clears the grid's 0x1000 bytes of cell heads, stores the origin (x, z of the
 * box's second vector) and the largest cell offsets (box[0] - box[1], x and z, clamped to 127) (verified shape; roles inferred). */
#include "grid.h"
#include "system.h"

void actor_grid_setup(ActorGrid *grid, RwV3d *box)
{
    RwV3d size;
    RwV3d *top;
    int max_x;
    int max_z;

    top = box + 1;
    size.x = box->x - box[1].x;
    size.y = box->y - top->y;
    size.z = box->z - top->z;
    memset(grid, 0, 0x1000);
    max_x = (int)size.x;
    max_z = (int)size.z;
    grid->origin_x = (int)box[1].x;
    grid->origin_z = (int)box[1].z;
    grid->max_x = max_x < 128 ? max_x : 127;
    grid->max_z = max_z < 128 ? max_z : 127;
}
