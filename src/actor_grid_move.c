/* actor_grid_move 0x1958c0: re-links an actor into the grid cell of its
 * current position (its attachment's target if attached) when the cell
 * has changed. */
#include "grid.h"
#include "attach.h"

void actor_grid_move(ActorGrid *grid, Actor *actor)
{
    RwV3d *position = &actor->pos;
    int cell;

    if (actor->attach)
        position = actor_target_position(actor->attach);
    cell = actor_grid_cell(grid, position);
    if (cell == actor->grid_cell)
        return;
    actor_grid_remove(grid, actor);
    actor_grid_link(grid, actor, cell);
}
