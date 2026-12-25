/* bfg_make_shot_gun 0x105788: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the record's
 * model and type are enums and its word 31 a float).
 * Creates the BFG's shot gun, a weapon actor (kind 12, type 0, projectile 131) at the position of model frame 2 with
 * the BFG's orientation, from creation data filled out of the BFG's settings, keeps it in the BFG's data (+0x20c)
 * and fills the shot projectile record (0x411720) from the BFG's shot settings; its lifetime uses the dart's range
 * and speed (verified: disassembly; roles inferred, bfg.h). */
#include "bfg.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "gameplay.h"
#include "attach.h"
#include "system.h"

void bfg_make_shot_gun(Actor *actor)
{
    BfgData *d = BFG(actor);
    BfgGunCreate data;
    RwV3d pos;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;

    memset(&data, 0, sizeof data);
    data.model = 0;
    data.section = -1;
    data.type = 306;
    data.mode_flags = 32;
    data.ammo = 10;
    data.damage = d->shot_damage;
    data.hit_kind = 0;
    data.lock_range = 100.0f;
    data.fire_rate = 0.5f;
    data.capacity = 1;
    data.burst_limit = 1;
    data.projectile_type = 131;
    data.fire_sound = 309;
    data.alt_fire_sound = 0;
    data.reload_sound = 472;
    data.hit_sound = 389;
    data.alt_hit_sound = 389;
    data.creature_hit_sound = 389;
    data.alt_creature_hit_sound = 389;
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->shot_gun = actor_create(KIND_WEAPON, 0, &pos, &matrix.matrix, &data, 0, 0);
    bfg_shot_record.model = PROJECTILE_MODEL_NONE;
    bfg_shot_record.blast_radius = d->shot_radius;
    bfg_shot_record.range = 150;
    bfg_shot_record.blast_inner = d->shot_radius;
    bfg_shot_record.speed = d->shot_speed;
    bfg_shot_record.spin = 0.0f;
    bfg_shot_record.type = PROJECTILE_SHOT;
    bfg_shot_record.damage = d->shot_damage;
    bfg_shot_record.section = PROJECTILE_WORD_01_NONE;
    bfg_shot_record.hit_type = HIT_TYPE_11;
    bfg_shot_record.lifetime = (int)(d->dart_range / d->dart_speed * 30.0f + 0.5f);
    bfg_shot_record.falloff = 0;
    bfg_shot_record.damage2 = 1;
    bfg_shot_record.hit_type2 = HIT_TYPE_12;
    bfg_shot_record.trail = -1;
    bfg_shot_record.hit_sound = 389;
    bfg_shot_record.flags = 0x20008309;
    bfg_shot_record.creature_hit_sound = 389;
    bfg_shot_record.lob_angle = 45.0f;
}
