/* actor_grid_insert_new 0x195860: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since position
 * is set in both arms of the if instead of starting at &actor->pos, which gives the original's second copy of the
 * grid move).
 * Links a new actor into the grid cell
 * of its position (its attachment's target if attached). */
#include "grid.h"
#include "attach.h"

void actor_grid_insert_new(ActorGrid *grid, Actor *actor)
{
    RwV3d *position;

    if (actor->attach)
        position = actor_target_position(actor->attach);
    else
        position = &actor->pos;
    actor_grid_link(grid, actor, actor_grid_cell(grid, position));
}
