/* creature_first_update_gun_alt 0x11d778: first update of the alternate
 * gun creature: when flag 2 is set it creates the gun-fire actor (kind 12,
 * 306) from the first record of its attack table 0x2b4960, with damage
 * scaled by gun_damage_scale and the type's damage factor, holds it as the
 * weapon, installs creature_update as the update hook, and runs it. */
#include "creature.h"

void creature_first_update_gun_alt(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    GunFireData data;
    AttackRecord *record;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        record = creature_attack_by_index(creature->type, creature_gun_alt_attacks, creature->anim->group, 0);
        memset(&data, 0, 256);
        data.word_00 = 0;
        data.word_04 = -1;
        data.word_0c = 306;
        data.word_1c = 32;
        data.word_20 = 32639;
        data.word_24 = 10;
        data.damage = (int)((float)*(int *)((char *)record + 0x18) * creature->gun_damage_scale
                            * creature_damage_factor(creature->template_model));
        data.word_34 = 100.0f;
        data.word_40 = 0.5f;
        data.word_44 = 1;
        data.word_48 = 1;
        data.word_30 = 0;
        data.fire_setting = 0x7b;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
        gun = actor_create(12, 306, pos, at, &data, (int)creature, 0);
        creature->weapon = gun;
        gun->owner = (Actor *)creature;
        ((Actor *)creature)->update = creature_update;
        creature->weapon_type = creature->weapon->type;
    }
    creature_update(actor);
}
