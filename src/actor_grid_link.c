/* actor_grid_link 0x195bb0: puts an actor at the front of a grid cell's
 * chain and records the cell in the actor. */
#include "grid.h"

void actor_grid_link(ActorGrid *grid, Actor *actor, int cell)
{
    actor->grid_cell = cell;
    actor->grid_next = grid->cells[cell];
    grid->cells[cell] = actor;
}
