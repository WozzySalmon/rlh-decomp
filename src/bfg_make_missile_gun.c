/* bfg_make_missile_gun 0x105568: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Creates the BFG's missile gun, a weapon actor (kind 12, type 0, projectile 129) at the position of model frame 8
 * with the BFG's orientation, from creation data filled out of the BFG's settings, keeps it in the BFG's data
 * (+0x210) and fills the missile projectile record (0x411650) from the BFG's missile settings (verified:
 * disassembly; roles inferred, bfg.h). */
#include "bfg.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "gameplay.h"
#include "attach.h"
#include "system.h"

void bfg_make_missile_gun(Actor *actor)
{
    BfgData *d = BFG(actor);
    int dmg;
    BfgGunCreate data;
    RwV3d pos;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;

    memset(&data, 0, sizeof data);
    data.model = 0;
    data.section = -1;
    data.type = 306;
    data.mode_flags = 32;
    data.tint = d->dart_tint;
    data.ammo = 10;
    data.damage = d->dart_damage;
    data.hit_kind = 0;
    data.lock_range = 100.0f;
    data.fire_rate = 0.5f;
    data.capacity = 1;
    data.burst_limit = 1;
    data.projectile_type = 129;
    data.fire_sound = 310;
    data.alt_fire_sound = 0;
    data.reload_sound = 0;
    data.hit_sound = 392;
    data.alt_hit_sound = 0;
    data.creature_hit_sound = 0;
    data.alt_creature_hit_sound = 0;
    bfg_bone_position(&pos, actor, 8);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->missile_gun = actor_create(KIND_WEAPON, 0, &pos, &matrix.matrix, &data, 0, 0);
    bfg_missile_record.blast_radius = d->missile_radius;
    bfg_missile_record.range = 250;
    dmg = d->missile_damage;
    bfg_missile_record.model = PROJECTILE_MODEL_MISSILE;
    bfg_missile_record.type = PROJECTILE_MISSILE;
    bfg_missile_record.section = PROJECTILE_WORD_01_NONE;
    bfg_missile_record.damage = dmg;
    bfg_missile_record.blast_inner = d->missile_radius * 0.25f;
    bfg_missile_record.hit_type = HIT_TYPE_4;
    bfg_missile_record.damage2 = 1;
    bfg_missile_record.hit_type2 = HIT_TYPE_12;
    bfg_missile_record.falloff = 15;
    bfg_missile_record.trail = -1;
    bfg_missile_record.speed = d->missile_speed;
    bfg_missile_record.flags = 0x5100;
    bfg_missile_record.spin = 0.0f;
    bfg_missile_record.heading_weight = d->missile_heading_weight;
    bfg_missile_record.lifetime = (int)((float)bfg_missile_record.range / bfg_missile_record.speed * 30.0f + 0.5f);
    bfg_missile_record.flight_sound = 463;
}
