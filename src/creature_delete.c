/* creature_delete 0x11ec38: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the four fields read
 * off the +0x168 data block's base built once into s1, and the weapon in a local assigned after the vermin release
 * so it stays in a0).
 * Tears a creature down: releases a vermin group (type 0x1f), deletes
 * the weapon it holds, leaves its formation, splits when its AI record says so (AI_DEATH_SPAWN: creature_death_spawn), clears its partner's word
 * in CREATURE_STATE_DEAD_FADE, extinguishes its fire and gives back the live-creature count (verified: it
 * reads and decrements creature_live_count, gp-relative). The fields it reads off the +0x168 data
 * block are reached through that block's base, which the original builds once (verified). */
#include "creature.h"
#include "gameplay.h"

void creature_delete(Creature *creature)
{
    char *data = ACTOR_DATA(creature);
    Actor *weapon;
    void *entry;

    if (creature->type == 0x1f)
        creature_release_vermin(creature);
    weapon = *(Actor **)(data + 0x74);
    if (weapon) {
        actor_delete(weapon);
        *(Actor **)(data + 0x74) = 0;
    }
    if (*(int *)(data + 0xc8) >= 0)
        formation_leave(creature);
    if (*(AiRecord **)(data + 0xe4) && (*(AiRecord **)(data + 0xe4))->info->flags & AI_DEATH_SPAWN)
        creature_death_spawn(creature);
    if (creature->state == CREATURE_STATE_DEAD_FADE && *(int **)(data + 0xd4))
        (*(int **)(data + 0xd4))[3] = 0;
    entry = 0;
    if (creature_burn_find(creature, &entry))
        creature_extinguish(entry);
    if ((creature->flags2 & CREATURE2_NOT_COUNTED) && creature_live_count > 0)
        creature_live_count = creature_live_count - 1;
}
