/* creature_first_update_weapon 0x11e048: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain
 * C: the empty asm that copied the new actor's pointer is no longer needed, nor the copy).
 * first update of a creature with a built-in gun: when flag 2 is set it creates the gun-fire actor (kind 12, 306)
 * with a fixed damage of 5 (the creation data: word +0x30 1, +0x34 100.0, +0x40 0.5, fire setting 0x77), at the
 * creature's attach point (or its own position and axes), keeps it as its weapon and records its type, installs
 * creature_update as the update hook and runs it (verified: the stores and calls). */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

void creature_first_update_weapon(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    GunFireData gun_data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address */

    if (actor->flags & 2) {
        memset(&gun_data, 0, 256);
        gun_data.word_00 = 0;
        gun_data.word_0c = 306;
        gun_data.word_04 = -1;
        gun_data.word_1c = 32;
        gun_data.word_20 = 32639;
        gun_data.word_24 = 10;
        gun_data.damage = 5;
        gun_data.word_30 = 1;
        gun_data.word_34 = 100.0f;
        gun_data.word_40 = 0.5f;
        gun_data.word_44 = 1;
        gun_data.word_48 = 1;
        gun_data.fire_setting = 0x77;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : &creature->back_axis);
        gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
        actor->update = creature_update;
        DATA_OWNER(Creature, data)->weapon_type = gun->type;
        DATA_OWNER(Creature, data)->weapon = gun;
    }
    creature_update(actor);
}
