/* creature_first_update_gun 0x11d608: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * First update of a gun-armed creature: when flag 2 is set it creates the gun-fire actor (kind 12, 306) from the
 * first record of the ranged attack table 0x2b47b8, with damage scaled by gun_damage_scale and the type's damage
 * factor and fire setting 0x77, holds it as the weapon (it records the creature as its owner) and records its
 * type, installs creature_update as the update hook, and runs it (verified: the stores and calls). */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

#define D(type, off) (*(type *)(data + (off)))
/* data +0x00 is Creature.template_model, +0x74 Creature.weapon, +0x6c Creature.weapon_type,
 * +0xa4 Creature.gun_damage_scale (the named fields change the built words here). */

void creature_first_update_gun(Actor *actor)
{
    Creature *creature = (Creature *)actor;
    char *data = ACTOR_DATA(actor);   /* the original works from the data block's address */
    GunFireData gun_data;
    AttackRecord *record;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        record = creature_attack_by_index(creature->type, creature_attacks_ranged, actor->anim->group, 0);
        memset(&gun_data, 0, 256);
        gun_data.model = 0;
        gun_data.kind = 306;
        gun_data.section = -1;
        gun_data.mode_flags = 32;
        gun_data.tint = 32639;
        gun_data.ammo = 10;
        gun_data.damage = (int)((float)record->damage * D(float, 0xa4)
                                * creature_damage_factor(D(int, 0)));
        gun_data.lock_range = 100.0f;
        gun_data.fire_rate = 0.5f;
        gun_data.fire_setting = 0x77;
        gun_data.hit_kind = 0;
        gun_data.capacity = 1;
        gun_data.burst_limit = 1;
        pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));  /* Creature.back_axis */
        gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
        D(int, 0x74) = (int)gun;
        ACTOR_FIELD(gun, int, 0xa0) = (int)actor;   /* Actor.owner */
        actor->update = creature_update;
        D(int, 0x6c) = ((Actor *)D(int, 0x74))->type;
    }
    creature_update(actor);
}
