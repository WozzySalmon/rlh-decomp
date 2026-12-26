/* actor_grid_move 0x1958c0: re-links an actor into the grid cell of its current position (its attachment's target if
 * attached) when the cell has changed.
 * Written this way to match: position is assigned in both arms of the attach if/else, so the else arm is a real block
 * behind the branch and the original's two position copies appear. */
#include "grid.h"
#include "attach.h"

void actor_grid_move(ActorGrid *grid, Actor *actor)
{
    RwV3d *position;
    int cell;

    if (actor->attach)
        position = actor_target_position(actor->attach);
    else
        position = &actor->pos;
    cell = actor_grid_cell(grid, position);
    if (cell == actor->grid_cell)
        return;
    actor_grid_remove(grid, actor);
    actor_grid_link(grid, actor, cell);
}
