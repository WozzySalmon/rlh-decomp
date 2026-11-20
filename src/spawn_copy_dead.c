/* spawn_copy_dead 0x103218: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 20 words, original 19; the
 * flag test's value and the result sit in other registers and the health branch is laid out differently (one word
 * more in ours); the plain if/return forms tried are further off; 2026-11-20: was a forced match, its register pin
 * and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the dead label sits between
 * the two tests and dead is pinned to v0.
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
    int dead;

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
    return dead;
}
