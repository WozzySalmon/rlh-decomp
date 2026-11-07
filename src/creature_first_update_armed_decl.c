/* creature_first_update_armed_decl 0x11dde8: first update of a creature armed from a declaration or a gun: on the first update, a model group 0x5c creature holds its declared weapon (a copy when spawned; creature_attach_weapon, 0xbba); groups 0x4b and 0x4c create a gun-fire actor (kind 12, 306) from the first record of the ranged attack table, damage scaled by gun_damage_scale and the type's damage factor, held as the weapon. It then installs creature_update as its update hook and runs it. */
#include "creature_update.h"

void creature_first_update_armed_decl(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    int group;

    if (!(actor->flags & 2))
        return;
    group = actor->anim->group;
    if (group == 0x5c && creature->weapon_decl != -1) {
        Actor *weapon = actor_by_decl_index(creature->weapon_decl);

        if (weapon) {
            if (creature->spawner)
                weapon = actor_spawn_item_at(weapon);
            creature_attach_weapon(creature, weapon, 0xbba);
        }
    } else if ((unsigned int)(actor->anim->group - 75) < 2) {
        AttackRecord *record;
        GunFireData data;
        RwV3d *pos;
        RwMatrix *at;
        Actor *gun;

        record = creature_attack_by_index(creature->type, creature_attacks_ranged, actor->anim->group, 0);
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
        data.fire_setting = 0x77;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
        gun = actor_create(12, 306, pos, at, &data, (int)creature, 0);
        creature->weapon = gun;
        gun->owner = (Actor *)creature;
        creature->weapon_type = creature->weapon->type;
    }
    actor->update = creature_update;
    creature_update(actor);
}
