/* bfg_make_dart_gun 0x105350: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 134 words, original 134;
 * every instruction is in its place; the -1 sits in a3 where the original has it in t1, which moves the 1 and the 12
 * with it).
 * * Creates the BFG's dart gun, a weapon actor (kind 12, type 0, projectile 133) at the position of model frame 2 with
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
    data.word_00 = 0;
    data.word_04 = -1;
    data.word_0c = 306;
    data.word_1c = 32;
    data.tint = d->dart_tint;
    data.word_24 = 10;
    data.damage = d->dart_damage;
    data.word_30 = 0;
    data.word_34 = 100.0f;
    data.word_40 = 0.5f;
    data.word_44 = 1;
    data.word_48 = 1;
    data.fire_setting = 133;
    data.word_a0 = 308;
    data.word_a4 = 0;
    data.word_a8 = 0;
    data.word_ac = 383;
    data.word_b0 = 0;
    data.word_b4 = 386;
    data.word_b8 = 0;
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->dart_gun = actor_create(KIND_WEAPON, 0, &pos, &matrix.matrix, &data, 0, 0);
    bfg_dart_record.range = (int)(d->dart_range + 0.5f);
    bfg_dart_record.blast_radius = 0.0f;
    bfg_dart_record.blast_inner = 0.0f;
    bfg_dart_record.damage = d->dart_damage;
    bfg_dart_record.damage2 = d->dart_damage2;
    bfg_dart_record.speed = d->dart_speed;
    bfg_dart_record.word_31 = 0.0f;
    bfg_dart_record.model = PROJECTILE_MODEL_NONE;
    bfg_dart_record.type = PROJECTILE_DART;
    bfg_dart_record.word_32 = -1;
    bfg_dart_record.falloff = 0;
    bfg_dart_record.flags = 0x20000144;
    bfg_dart_record.tint = d->dart_tint;
    bfg_dart_record.hit_type = 1;
    bfg_dart_record.word_22 = d->dart_word_19;
    bfg_dart_record.hit_type2 = 12;
    bfg_dart_record.word_23 = d->dart_word_18;
    bfg_dart_record.word_01 = -1;
    bfg_dart_record.lifetime = (int)(d->dart_range / d->dart_speed * 30.0f + 0.5f);
}
