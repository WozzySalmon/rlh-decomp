/* spawn_copy_dead 0x103218: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 20 words, original 19; the
 * computed path keeps its own `jr ra` (the xori in its delay slot) where the original falls into the shared
 * epilogue, and the health test is a branch-likely; 2026-11-20: closer from 12, the flags word and the flag bit in
 * one variable (v1) and the health branch first; was a forced match, its register pin and empty asm dropped by the
 * owner's rule of 2026-11-19).
 * Whether a spawner slot's creature is gone: the
 * slot is empty, its record was reused (serial differs), its actor has
 * flag 1 set, or (health_counts) its health is 0 or less. Returns 1/0.
 *
 * The original's shape, from its instructions: the empty/serial `return 1`
 * is one block between the two tests (the `dead:` label after the first
 * test and the two gotos give that), and the last three results share one
 * epilogue with `dead` in v0. */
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
        if (health_counts)
            dead = !(hidden < ACTOR_HEALTH(actor));
        else
            dead = 0;
    }
    return dead;
}
