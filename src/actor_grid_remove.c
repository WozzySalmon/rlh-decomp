/* actor_grid_remove 0x195958: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since an empty asm
 * ("=r"(cur) : "0"(n)) makes cur a separate register holding n, so the tests read n and the load reads cur (a
 * compiler nudge)).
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
    n = cur->grid_next;
    for (;;) {
        if (n == actor) {
            cur->grid_next = next;
            n = next;
        }
        if (n == 0)
            break;
        /* nudge: cur is a separate register holding n, so the tests below read n and the load reads cur */
        asm("" : "=r"(cur) : "0"(n));
        if (n == next)
            break;
        n = cur->grid_next;
    }
}
