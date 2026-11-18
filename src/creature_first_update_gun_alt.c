/* creature_first_update_gun_alt 0x11d778: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * it works from the kind's data block (ACTOR_DATA, the original's addiu s2,actor,360) and keeps the stores in
 * creature_first_update_gun's order).
 * First update of the alternate gun creature: when flag 2 is set it creates the gun-fire actor (kind 12,
 * 306) from the first record of its attack table 0x2b4960, with damage scaled by gun_damage_scale and the
 * type's damage factor, holds it as the weapon, installs creature_update as the update hook, and runs it. */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

#define D(type, off) (*(type *)(data + (off)))
/* Creature.weapon is read through the data block's base: the named field's offset minus the
 * Actor part of Creature keeps the original's address arithmetic. */
#define WEAPON_OFFSET ((int)&((Creature *)0)->weapon - (int)sizeof(Actor))

void creature_first_update_gun_alt(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address */
    GunFireData gun_data;
    AttackRecord *record;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        record = creature_attack_by_index(creature->type, creature_gun_alt_attacks, actor->anim->group, 0);
        memset(&gun_data, 0, 256);
        gun_data.word_00 = 0;
        gun_data.word_0c = 306;
        gun_data.word_04 = -1;
        gun_data.word_1c = 32;
        gun_data.word_20 = 32639;
        gun_data.word_24 = 10;
        gun_data.damage = (int)((float)record->damage
                                * DATA_OWNER(Creature, data)->gun_damage_scale
                                * creature_damage_factor(creature->template_model));
        gun_data.word_34 = 100.0f;
        gun_data.word_40 = 0.5f;
        gun_data.fire_setting = 0x7b;
        gun_data.word_30 = 0;
        gun_data.word_44 = 1;
        gun_data.word_48 = 1;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
        gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
        D(int, WEAPON_OFFSET) = (int)gun;
        ACTOR_FIELD(gun, int, 0xa0) = (int)actor;
        actor->update = creature_update;
        DATA_OWNER(Creature, data)->weapon_type = ((Actor *)D(int, WEAPON_OFFSET))->type;
    }
    creature_update(actor);
}
