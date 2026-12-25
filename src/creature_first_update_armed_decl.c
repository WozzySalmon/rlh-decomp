/* creature_first_update_armed_decl 0x11dde8: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * since it works from the kind's data block (ACTOR_DATA, the original's addiu s2,actor,360) for the weapon
 * declaration, spawner, gun damage scale, weapon, weapon type and the damage factor's model word, keeps its
 * sibling creature_first_update_gun_alt's store order in the gun data, and the group is read once into a local).
 * First update of a creature armed from a declaration or a gun: on the first update, a model group 0x5c creature
 * holds its declared weapon (a copy when spawned; creature_attach_weapon, 0xbba); groups 0x4b and 0x4c create a
 * gun-fire actor (kind 12, 306) from the first record of the ranged attack table, damage scaled by
 * gun_damage_scale and the type's damage factor, held as the weapon. It then installs creature_update as its
 * update hook and runs it. */
#include "creature_update.h"
#include "actor_kind.h"

#define D(type, off) (*(type *)(data + (off)))
/* Creature.weapon is read through the data block's base: the named field's offset minus the
 * Actor part of Creature keeps the original's address arithmetic. */
#define WEAPON_OFFSET ((int)&((Creature *)0)->weapon - (int)sizeof(Actor))

void creature_first_update_armed_decl(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address */
    int group;

    if (!(actor->flags & 2))
        return;
    group = actor->anim->group;
    if (group == 0x5c && DATA_OWNER(Creature, data)->weapon_decl != -1) {
        Actor *weapon = actor_by_decl_index(DATA_OWNER(Creature, data)->weapon_decl);

        if (weapon) {
            if (DATA_OWNER(Creature, data)->spawner)
                weapon = actor_spawn_item_at(weapon);
            creature_attach_weapon(creature, weapon, 0xbba);
        }
    } else if ((unsigned int)(actor->anim->group - 75) < 2) {
        AttackRecord *record;
        GunFireData gun_data;
        RwV3d *pos;
        RwMatrix *at;
        Actor *gun;

        record = creature_attack_by_index(creature->type, creature_attacks_ranged, actor->anim->group, 0);
        memset(&gun_data, 0, 256);
        gun_data.model = 0;
        gun_data.kind = 306;
        gun_data.section = -1;
        gun_data.mode_flags = 32;
        gun_data.tint = 32639;
        gun_data.ammo = 10;
        gun_data.damage = (int)((float)record->damage
                                * DATA_OWNER(Creature, data)->gun_damage_scale
                                * creature_damage_factor(DATA_OWNER(Creature, data)->template_model));
        gun_data.lock_range = 100.0f;
        gun_data.fire_rate = 0.5f;
        gun_data.projectile_type = 0x77;
        gun_data.hit_kind = 0;
        gun_data.capacity = 1;
        gun_data.burst_limit = 1;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach)
                                           : (RwV3d *)((char *)creature + 0x60));
        gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
        D(int, WEAPON_OFFSET) = (int)gun;
        ACTOR_FIELD(gun, int, 0xa0) = (int)actor;
        DATA_OWNER(Creature, data)->weapon_type = ((Actor *)D(int, WEAPON_OFFSET))->type;
    }
    actor->update = creature_update;
    creature_update(actor);
}
