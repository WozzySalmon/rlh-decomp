/* bfg_make_missile_gun 0x105568: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 136 words, original
 * 136; 2026-11-17, r1509: the record's stores follow the matching shot gun's shape with pinned constants; left is the
 * first scheduler's order of the word_31 zero store, the range store and the constant 12)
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
    /* nudge: pin the record's constants to the registers the original uses, so sched1 emits its store order. */
    register int v_range asm("$4");
    register int v_dmg asm("$7");
    register int v_type asm("$6");
    register int v_hit asm("$12");
    register int v_dmg2 asm("$9");
    register int v_hit2 asm("$10");
    register int v_fall asm("$11");
    register int v_flags asm("$13");
    register int v_neg asm("$14");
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
    /* model and word_31 first, as in the matching shot gun */
    *(void **)&bfg_missile_record.model = (void *)127;
    bfg_missile_record.word_31 = 0;
    v_dmg = d->missile_damage;
    bfg_missile_record.blast_radius = d->missile_radius;
    v_range = 250;
    bfg_missile_record.range = v_range;
    v_type = 129;
    bfg_missile_record.type = v_type;
    bfg_missile_record.damage = v_dmg;
    bfg_missile_record.blast_inner = d->missile_radius * 0.25f;
    bfg_missile_record.speed = d->missile_speed;
    v_hit = 4;
    v_neg = -1;
    bfg_missile_record.word_01 = v_neg;
    bfg_missile_record.hit_type = v_hit;
    v_dmg2 = 1;
    v_fall = 15;
    v_flags = 0x5100;
    bfg_missile_record.damage2 = v_dmg2;
    v_hit2 = 12;
    bfg_missile_record.hit_type2 = v_hit2;
    bfg_missile_record.falloff = v_fall;
    bfg_missile_record.word_32 = v_neg;
    bfg_missile_record.flags = v_flags;
    bfg_missile_record.word_21 = d->missile_word_31;
    bfg_missile_record.lifetime = (int)((float)v_range / bfg_missile_record.speed * 30.0f + 0.5f);
    v_range = 463;
    bfg_missile_record.word_43 = v_range;
}
