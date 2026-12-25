/* bfg_make_dart_gun 0x105350: MATCH (match_check.py).
 * Creates the BFG's dart gun, a weapon actor (kind 12, type 0, projectile 133) at the position of model frame 2 with
 * the BFG's orientation, from creation data filled out of the BFG's settings, keeps it in the BFG's data (+0x208) and
 * fills the dart projectile record (0x411580) from the BFG's dart settings (verified: disassembly; roles inferred,
 * bfg.h). */
#include "bfg.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "gameplay.h"
#include "attach.h"
#include "system.h"

void bfg_make_dart_gun(Actor *actor)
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
    data.tint = d->dart_tint;
    data.ammo = 10;
    data.damage = d->dart_damage;
    data.hit_kind = 0;
    data.lock_range = 100.0f;
    data.fire_rate = 0.5f;
    data.capacity = 1;
    data.burst_limit = 1;
    data.projectile_type = 133;
    data.fire_sound = 308;
    data.alt_fire_sound = 0;
    data.reload_sound = 0;
    data.hit_sound = 383;
    data.alt_hit_sound = 0;
    data.creature_hit_sound = 386;
    data.alt_creature_hit_sound = 0;
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->dart_gun = actor_create(KIND_WEAPON, 0, &pos, &matrix.matrix, &data, 0, 0);
    bfg_dart_record.model = PROJECTILE_MODEL_NONE;
    bfg_dart_record.section = PROJECTILE_WORD_01_NONE;
    bfg_dart_record.range = (int)(d->dart_range + 0.5f);
    bfg_dart_record.blast_radius = 0.0f;
    bfg_dart_record.type = PROJECTILE_DART;
    bfg_dart_record.damage = d->dart_damage;
    bfg_dart_record.damage2 = d->dart_damage2;
    bfg_dart_record.trail = -1;
    bfg_dart_record.flags = 0x20000144;
    bfg_dart_record.hit_type = HIT_TYPE_1;
    bfg_dart_record.blast_inner = 0.0f;
    bfg_dart_record.falloff = 0;
    bfg_dart_record.hit_type2 = HIT_TYPE_12;
    bfg_dart_record.speed = d->dart_speed;
    bfg_dart_record.spin = 0.0f;
    bfg_dart_record.tint = d->dart_tint;
    bfg_dart_record.beam_length = d->dart_beam_length;
    bfg_dart_record.beam_width = d->dart_beam_width;
    bfg_dart_record.lifetime = (int)(d->dart_range / d->dart_speed * 30.0f + 0.5f);
}
