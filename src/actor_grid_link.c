/* actor_grid_link 0x195bb0: Puts an actor at the front of a grid cell's chain and records the cell in the actor.
 * Written this way to match: the cell store in a block of its own. */
#include "grid.h"

void actor_grid_link(ActorGrid *grid, Actor *actor, int cell)
{
    actor->grid_cell = cell;
    actor->grid_next = grid->cells[cell];
    do {   /* nudge: a block of its own keeps the original's instruction order */
        grid->cells[cell] = actor;
    } while (0);
}
