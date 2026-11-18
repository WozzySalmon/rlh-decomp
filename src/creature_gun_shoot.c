/* creature_gun_shoot 0x11d8e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the weapon and its
 * type are written and read through the data block's address (ACTOR_DATA, offsets 0x74 and 0x6c) with the same int
 * casts as creature_first_update_gun, and word_0c is set before word_04).
 * First update of a gun creature: when flag 2 is set it creates the gun-fire actor (kind 12, type 306, damage 10)
 * at its attach point, holds it as the weapon, installs creature_update as the update hook, and runs it. */
#include "creature.h"
#include "actor_kind.h"

void creature_gun_shoot(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address */
    GunFireData gun_data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        memset(&gun_data, 0, 256);
        gun_data.word_00 = 0;
        gun_data.word_0c = 306;
        gun_data.word_04 = -1;
        gun_data.word_1c = 32;
        gun_data.word_20 = 0xffff;
        gun_data.word_24 = 10;
        gun_data.damage = 10;
        gun_data.word_30 = 1;
        gun_data.word_34 = 100.0f;
        gun_data.word_40 = 1.0f;
        gun_data.word_44 = 1;
        gun_data.word_48 = 1;
        gun_data.fire_setting = 120;
        gun_data.word_a0 = 315;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : &creature->back_axis);
        gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
        *(int *)((char *)data + (int)&((Creature *)0)->weapon - 0x168) = (int)gun;                  /* creature->weapon */
        *(int *)((char *)gun + (int)&((Actor *)0)->owner) = (int)actor;  /* gun->owner */
        actor->update = creature_update;
        *(int *)((char *)data + (int)&((Creature *)0)->weapon_type - 0x168) = ((Actor *)*(int *)((char *)data + (int)&((Creature *)0)->weapon - 0x168))->type;   /* creature->weapon_type */
    }
    creature_update(actor);
}
