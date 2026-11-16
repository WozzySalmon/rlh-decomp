/* bfg_make_missile_gun 0x105568: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 136 words, original
 * 136; the creation data, the call and the record's values and instruction set match: only the schedule and
 * registers of the projectile record's stores and the float arithmetic differ, tried by reordering the record's
 * assignments)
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
    data.fire_setting = 129;
    data.word_a0 = 310;
    data.word_a4 = 0;
    data.word_a8 = 0;
    data.word_ac = 392;
    data.word_b0 = 0;
    data.word_b4 = 0;
    data.word_b8 = 0;
    bfg_bone_position(&pos, actor, 8);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->missile_gun = actor_create(KIND_WEAPON, 0, &pos, &matrix.matrix, &data, 0, 0);
    bfg_missile_record.damage2 = 1;
    bfg_missile_record.damage = d->missile_damage;
    bfg_missile_record.blast_radius = d->missile_radius;
    bfg_missile_record.blast_inner = d->missile_radius * 0.25f;
    bfg_missile_record.speed = d->missile_speed;
    bfg_missile_record.type = 129;
    bfg_missile_record.hit_type = 4;
    bfg_missile_record.model = 127;
    bfg_missile_record.flags = 0x5100;
    bfg_missile_record.word_21 = d->missile_word_31;
    bfg_missile_record.range = 250;
    bfg_missile_record.hit_type2 = 12;
    bfg_missile_record.falloff = 15;
    bfg_missile_record.word_32 = -1;
    bfg_missile_record.word_01 = -1;
    bfg_missile_record.word_31 = 0;
    bfg_missile_record.lifetime = (int)((float)bfg_missile_record.range / bfg_missile_record.speed * 30.0f + 0.5f);
    bfg_missile_record.word_43 = 463;
}
