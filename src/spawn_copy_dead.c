/* spawn_copy_dead 0x103218: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the dead label
 * sits between the two tests and dead is pinned to v0).
 * Whether a spawner slot's creature is gone: the
 * slot is empty, its record was reused (serial differs), its actor has
 * flag 1 set, or (health_counts) its health is 0 or less. Returns 1/0.
 *
 * The original's shape, from its instructions: the empty/serial `return 1`
 * is one block between the two tests (the `dead:` label after the first
 * test and the two gotos give that), and the last three results share one
 * epilogue with `dead` in v0. No C form gave v0 for `dead`, so it is pinned
 * to $2; the empty asm (it writes no instruction) keeps the return's
 * epilogue block from collapsing into the computed path, which otherwise
 * duplicates the `jr ra`. */
#include "scriptent.h"

int spawn_copy_dead(SpawnSlot *slot, int health_counts)
{
    Actor *actor = slot->actor;
    int hidden;
    register int dead asm("$2");

    if ((int)actor > 0)
        goto live;
dead:
    return 1;
live:
    if (ACTOR_SERIAL(actor) != slot->serial)
        goto dead;
    hidden = actor->flags & 1;
    dead = 1;
    if (!hidden) {
        if (!health_counts)
            dead = 0;
        else
            dead = !(hidden < ACTOR_HEALTH(actor));
    }
    asm volatile("" : "=r"(dead) : "0"(dead));
    return dead;
}
