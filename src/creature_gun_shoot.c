/* creature_gun_shoot 0x11d8e8: first update of a gun creature: when flag 2 is set it creates the gun-fire actor (kind 12, type 306, damage 10) at its attach point, holds it as the weapon, installs creature_update as the update hook, and runs it. */
#include "creature.h"

void creature_gun_shoot(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    GunFireData data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        memset(&data, 0, 256);
        data.word_00 = 0;
        data.word_04 = -1;
        data.word_0c = 306;
        data.word_1c = 32;
        data.word_20 = 0xffff;
        data.word_24 = 10;
        data.damage = 10;
        data.word_30 = 1;
        data.word_34 = 100.0f;
        data.word_40 = 1.0f;
        data.word_44 = 1;
        data.word_48 = 1;
        data.fire_setting = 120;
        data.word_a0 = 315;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
        gun = actor_create(12, 306, pos, at, &data, (int)creature, 0);
        creature->weapon = gun;
        gun->owner = (Actor *)creature;
        actor->update = creature_update;
        creature->weapon_type = creature->weapon->type;
    }
    creature_update(actor);
}
