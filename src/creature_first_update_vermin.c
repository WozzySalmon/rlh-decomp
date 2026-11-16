/* creature_first_update_vermin 0x11dbb0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the weapon's two damage words are scaled through a local data base (the original's addiu s0,s0,360 and 44/92(s0)
 * reads), the health is read off the actor (ACTOR_HEALTH, 620(s1)), and the model word is read through a pointer
 * type so GCC's alias sets keep the second factor call's argument load above the first damage store, as the
 * original schedules it).
 * First update of a vermin-carrying creature (runs while its enable trigger is set). On the first update it takes
 * its declared weapon (a copy when it was spawned), holds it (creature_attach_weapon, 0x3fc) and scales the
 * weapon's two damage words by gun_damage_scale and the type's damage factor.
 * Unless the state has CREATURE_STATE_DYING it
 * then makes vermin (vermin_spawn) and, except in CREATURE_STATE_COVER_SHOOT (or
 * CREATURE_STATE_PATROL_ATTACK outside phase 1), sets flags2
 * 0x100 at a quarter of its health and clears it at full health; with 0x100 set it releases one
 * (vermin_release_one). Ends in creature_update. */
#include "creature_update.h"
#include "trigger.h"
#include "weapon.h"
#include "vermin.h"

#define D(type, off) (*(type *)(data + (off)))

void creature_first_update_vermin(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address (its frame saves a register for it) */
    Actor *weapon;

    if (!trigger_get(D(int, 0xa0)))
        return;
    if ((actor->flags & 2) && D(int, 0x28) != -1) {
        weapon = actor_by_decl_index(D(int, 0x28));
        if (weapon) {
            if (D(void *, 0x10))
                weapon = actor_spawn_item_at(weapon);
            creature_attach_weapon(creature, weapon, 0x3fc);
            if (actor_is_weapon(weapon)) {
                char *wdata = ACTOR_DATA(weapon);   /* the original builds the weapon's data base once (addiu s0,s0,360) */
                /* nudge: the model word is read through a pointer type so that GCC's alias sets keep the
                   second factor call's argument load out of the damage stores' shadow, as the original's
                   schedule has it; the word is an int (creature.h template_model), the bits are the same */
                *(int *)(wdata + 0x2c) = (int)((float)*(int *)(wdata + 0x2c) * D(float, 0xa4)
                                              * creature_damage_factor((int)*(void **)(data + 0)) + 0.5f);
                *(int *)(wdata + 0x5c) = (int)((float)*(int *)(wdata + 0x5c) * D(float, 0xa4)
                                              * creature_damage_factor((int)*(void **)(data + 0)) + 0.5f);
            }
        }
    }
    if (!(creature->state & CREATURE_STATE_DYING)) {
        vermin_spawn(actor);
        if (creature->state != CREATURE_STATE_COVER_SHOOT
            && (creature->state != CREATURE_STATE_PATROL_ATTACK || D(int, 0xf0) == 1)) {
            if ((float)ACTOR_HEALTH(actor) <= (float)D(unsigned int, 0x18) * 0.25f)
                actor->flags2 |= 0x100;
            else if (ACTOR_HEALTH(actor) >= (int)D(unsigned int, 0x18) - 1)
                actor->flags2 &= ~0x100u;
            if (actor->flags2 & 0x100)
                vermin_release_one(actor);
        }
    }
    creature_update(actor);
}
