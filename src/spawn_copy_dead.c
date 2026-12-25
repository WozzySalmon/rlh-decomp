/* spawn_copy_dead 0x103218: byte for byte the original's (match_check.py: MATCH, 2026-12-24, the result set to 0
 * before the health test, and the health worked on in the same variable).
 * Whether a spawner slot's creature is gone: the slot is empty, its record was reused (its
 * serial differs), its actor has flag 1 set, or (with health_counts) its health is 0 or less. Returns 1 or 0.
 * The empty slot's `return 1` is one block between the two tests, which the label and the two gotos give; the last
 * three results share one end, with the result in one variable all the way (verified: the words). */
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
    hidden = actor->flags;
    hidden &= 1;
    dead = 1;
    if (!hidden) {
        dead = 0;
        if (health_counts) {
            dead = ACTOR_HEALTH(actor);
            dead = hidden < dead;       /* hidden is 0 here: whether health is left */
            dead ^= 1;
        }
    }
    return dead;
}
