/* boss57_arm 0x108030: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Boss 0x57 makes the gun-fire actor (kind 12, 306) it fires with, at its attach point (or its own position and
 * axes), with damage 75 and fire setting 127, keeps it in boss57_weapon and makes itself its owner (verified: the
 * stores and calls). */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

void boss57_arm(Creature *creature)
{
    GunFireData gun_data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    memset(&gun_data, 0, 256);
    gun_data.model = 0;
    gun_data.kind = 306;
    gun_data.section = -1;
    gun_data.mode_flags = 32;
    gun_data.tint = 32639;
    gun_data.ammo = 1;
    gun_data.damage = 75;
    gun_data.hit_kind = 0;
    gun_data.lock_range = 100.0f;
    gun_data.fire_rate = 0;
    gun_data.capacity = 1;
    gun_data.burst_limit = 1;
    gun_data.fire_setting = 127;
    gun_data.inner_radius = 1.0f;
    gun_data.falloff = 1.0f;
    pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : &creature->back_axis);
    gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
    /* The 4-byte memcpy, not `boss57_weapon = gun`: with a plain assignment
     * sched1 sinks the global store below the owner store and the epilogue
     * loads; the original has it first (verified: the words). */
    memcpy(&boss57_weapon, &gun, sizeof(gun));
    gun->owner = (Actor *)creature;
}
