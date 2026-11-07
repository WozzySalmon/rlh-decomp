/* creature_first_update_vermin 0x11dbb0: first update of a vermin-carrying creature (runs while its enable trigger is set). On the first update it takes its declared weapon (a copy when it was spawned), holds it (creature_attach_weapon, 0x3fc) and scales the weapon's two damage words by gun_damage_scale and the type's damage factor. Unless state bit 0x4000000 is set it then makes vermin (vermin_spawn) and, except in state 0x30000024 (or 0x50000007 outside phase 1), sets flags2 0x100 at a quarter of its health and clears it at full health; with 0x100 set it releases one (vermin_release_one). Ends in creature_update. */
#include "creature_update.h"
#include "trigger.h"
#include "weapon.h"
#include "vermin.h"

#define D(type, off) (*(type *)(data + (off)))

void creature_first_update_vermin(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = (char *)actor + 0x168;   /* the original works from the data block's address (its frame saves a register for it) */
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
                ACTOR_FIELD(weapon, int, 0x194) =
                    (int)((float)ACTOR_FIELD(weapon, int, 0x194) * D(float, 0xa4)
                          * creature_damage_factor(D(int, 0)) + 0.5f);
                ACTOR_FIELD(weapon, int, 0x1c4) =
                    (int)((float)ACTOR_FIELD(weapon, int, 0x1c4) * D(float, 0xa4)
                          * creature_damage_factor(D(int, 0)) + 0.5f);
            }
        }
    }
    if (!(creature->state & 0x4000000)) {
        vermin_spawn(actor);
        if (creature->state != 0x30000024
            && (creature->state != 0x50000007 || D(int, 0xf0) == 1)) {
            if ((float)D(short, 0x104) <= (float)D(unsigned int, 0x18) * 0.25f)
                actor->flags2 |= 0x100;
            else if (D(short, 0x104) >= (int)D(unsigned int, 0x18) - 1)
                actor->flags2 &= ~0x100u;
            if (actor->flags2 & 0x100)
                vermin_release_one(actor);
        }
    }
    creature_update(actor);
}
