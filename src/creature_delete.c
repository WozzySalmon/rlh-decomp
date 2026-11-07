/* creature_delete 0x11ec38: tears a creature down: releases a vermin group (type 0x1f), deletes
 * the weapon it holds, leaves its formation, spawns its death effect, clears its partner's word
 * in state 0x4000007, extinguishes its fire and gives back the live-creature count (verified: it reads and decrements creature_live_count, gp-relative). */
#include "creature.h"
#include "gameplay.h"

void creature_delete(Creature *creature)
{
    void *entry;

    if (creature->type == 0x1f)
        creature_release_vermin(creature);
    if (creature->weapon) {
        actor_delete(creature->weapon);
        creature->weapon = 0;
    }
    if (creature->formation_index >= 0)
        formation_leave(creature);
    if (creature->link && (creature->link->actor->flags2 & CREATURE2_SHAKE_QUEUED))
        creature_death_spawn(creature);
    if (creature->state == 0x4000007 && creature->partner)
        creature->partner[3] = 0;
    entry = 0;
    if (creature_burn_find(creature, &entry))
        creature_extinguish(entry);
    if ((creature->flags2 & CREATURE2_NOT_COUNTED) && creature_live_count > 0)
        creature_live_count = creature_live_count - 1;
}
