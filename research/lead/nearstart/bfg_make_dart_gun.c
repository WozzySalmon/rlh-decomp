/* bfg_make_dart_gun 0x105350, closer start text (2 words off: src/ is 8): with three more of the record's fields as
 * enumerations (hit_type, hit_type2, tint; inferred) every register is right, and only two stores are swapped: the
 * original stores word_32 before the division and flags after it, ours the other way round. In the first scheduling pass
 * the flags' store wins since its constant's register dies there while the -1 is needed again (word_01); in the
 * original the -1's wins (why is open: 6,144 choices of enumerated fields and orders of these three tried). */
#include "bfg.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "gameplay.h"
#include "attach.h"
#include "system.h"
typedef enum { Ehit_type_0, Ehit_type_N = 0x7fffffff } Ehit_type;
typedef enum { Ehit_type2_0, Ehit_type2_N = 0x7fffffff } Ehit_type2;
typedef enum { Elifetime_0, Elifetime_N = 0x7fffffff } Elifetime;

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
    bfg_dart_record.model = PROJECTILE_MODEL_NONE;
    bfg_dart_record.range = (int)(d->dart_range + 0.5f);
    bfg_dart_record.blast_radius = 0.0f;
    bfg_dart_record.type = PROJECTILE_DART;
    bfg_dart_record.damage = d->dart_damage;
    bfg_dart_record.damage2 = d->dart_damage2;
    *(Ehit_type *)&bfg_dart_record.hit_type = (Ehit_type)(1);
    bfg_dart_record.word_01 = -1;
    bfg_dart_record.blast_inner = 0.0f;
    bfg_dart_record.falloff = 0;
    *(Ehit_type2 *)&bfg_dart_record.hit_type2 = (Ehit_type2)(12);
    bfg_dart_record.speed = d->dart_speed;
    bfg_dart_record.flags = 0x20000144;
    bfg_dart_record.word_31 = 0.0f;
    bfg_dart_record.tint = d->dart_tint;
    bfg_dart_record.word_22 = d->dart_word_19;
    bfg_dart_record.word_23 = d->dart_word_18;
    bfg_dart_record.word_32 = -1;
    *(Elifetime *)&bfg_dart_record.lifetime = (Elifetime)((int)(d->dart_range / d->dart_speed * 30.0f + 0.5f));
}
