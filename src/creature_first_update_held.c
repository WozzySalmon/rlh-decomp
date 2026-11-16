/* creature_first_update_held 0x11dfc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * First update of a creature that holds a declared item: on the first update, if it has a declared weapon
 * (weapon_decl not -1) that exists, it is attached as attach mode 7 (a copy of it when the creature was spawned;
 * creature_attach_weapon). Then it runs creature_update (this one does not install it as the update hook: verified
 * from the disassembly, which has no store to the hook). */
#include "creature_update.h"

void creature_first_update_held(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    int *data = &creature->template_model;   /* the data block from +0x168: the original reads weapon_decl (data[10]) and spawner (data[4]) through it */

    if (actor->flags & 2) {
        if (data[10] != -1) {
            Actor *weapon = actor_by_decl_index(data[10]);

            if (weapon) {
                if (data[4])
                    weapon = actor_spawn_item_at(weapon);
                creature_attach_weapon(creature, weapon, 7);
            }
        }
    }
    creature_update(actor);
}
