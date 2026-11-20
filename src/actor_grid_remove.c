/* actor_grid_remove 0x195958: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 25 words, original 24;
 * the list walk's loop is laid out differently: ours jumps to the test where the original enters it with a nop and
 * keeps the next link's load in a branch-likely's delay slot (one word more in ours); 2026-11-20: was a forced
 * match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: an empty asm
 * ("=r"(cur) : "0"(n)) makes cur a separate register holding n, so the tests read n and the load reads cur (a
 * compiler nudge).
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
        cur = n;
        if (n == next)
            break;
        n = cur->grid_next;
    }
}
