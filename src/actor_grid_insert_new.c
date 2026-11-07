/* actor_grid_insert_new 0x195860: links a new actor into the grid cell
 * of its position (its attachment's target if attached). */
#include "grid.h"
#include "attach.h"

void actor_grid_insert_new(ActorGrid *grid, Actor *actor)
{
    RwV3d *position = &actor->pos;

    if (actor->attach)
        position = actor_target_position(actor->attach);
    actor_grid_link(grid, actor, actor_grid_cell(grid, position));
}
