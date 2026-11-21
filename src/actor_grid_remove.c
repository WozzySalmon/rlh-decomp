/* actor_grid_remove 0x195958: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the walk is a
 * do-while that tests the next link for 0 and for the removed actor's own next link).
 * Takes an actor out of the chain of its grid
 * cell (as the original walks it, including its early outs). */
#include "grid.h"

void actor_grid_remove(ActorGrid *grid, Actor *actor)
{
    Actor **head = &grid->cells[actor->grid_cell];
    Actor *cur = *head;
    Actor *next = actor->grid_next;
    Actor *n;

    if (actor == cur) {
        *head = next;
        return;
    }
    if (cur == 0 || cur == next)
        return;
    do {
        n = cur->grid_next;
        if (n == actor) {
            cur->grid_next = next;
            n = next;
        }
        cur = n;
    } while (n != 0 && n != next);
}
