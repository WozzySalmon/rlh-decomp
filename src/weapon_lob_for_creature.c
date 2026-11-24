/* weapon_lob_for_creature 0x14b888: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 164 words, original
 * 164; record fill and direction copy before VU0 length (+0x60..+0xa4) schedule in a different order and use 3
 * float regs instead of 2).
 * a creature throws a lobbed shot (projectile type 0x7c). Builds an AmmoRecord on the stack: the model word of the
 * creature's animation, type 124, the three integer/float arguments (+0x1c, +0x2c, +0x30, +0x34), the speed = the
 * length of the throw vector, a random spin (rand_float_range 2.5 to 7.5, at +0x7c), flags 0x80081, the life in
 * updates (life_frames = life x 30 + 0.5) and in seconds (+0x40), and the velocity: the throw vector made
 * horizontal, normalised and scaled by speed x cos 45 degrees, with y = speed x sin 45 degrees (cos_table /
 * sin_table entry 256). The actor (kind 19) is created at the creature's attach position (or its own) with
 * the attach matrix (or the creature's rows) and owned by the creature; its model scale and pose copy the
 * creature's; `del` (t0) deletes the creature afterwards.
 * Returns the new actor (verified from the words; the argument roles inferred). */
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "actor_create.h"
#include "creature.h"
#include "maths.h"
#include "rand.h"
#include "system.h"

/* The length of v on VU0 with the root left in v0 ($2) (verified). */
static __inline__ float length_v0(RwV3d *v)
{
    float r;

    /* nudge: non-volatile asm with memory input lets GCC schedule the record stores cleanly;
     * cfc2 overwrites v0 here, where no other value is live */
    __asm__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(v), "m"(*v));
    return r;
}

Actor *weapon_lob_for_creature(float life, float f13, float f14, Creature *creature, RwV3d *direction,
                               int a2, int a3, int del)
{
    AmmoRecord record;
    char pad[0x30];                               /* the original's frame has 52 bytes here (open) */
    RwV3d *p;
    RwV3d *pv;
    AmmoRecord *r = &record;
    RwV3d vec __attribute__((aligned(16)));
    RwV3d horiz __attribute__((aligned(16)));
    RwMatrix matrix;
    Actor *shot;

    memset(&record, 0, sizeof(record));
    record.shape = ((Actor *)creature)->anim->group;
    record.type = 124;
    record.w1c = a2;
    record.w20 = 4;
    record.f2c = f14;
    record.f30 = f13;
    record.w34 = a3;
    record.range = 0;
    pv = &vec;
    pv->x = direction->x;
    pv->y = direction->y;
    pv->z = direction->z;
    record.speed = length_v0(pv);
    *(float *)&record.w7c = rand_float_range(2.5f, 7.5f);
    *(float *)&record.life_seconds = life;
    record.flags = 0x80081;
    record.life_frames = (int)(life * 30.0f + 0.5f);
    record.trail = -1;
    vec.x = direction->x;
    vec.y = 0.0f;
    vec.z = direction->z;
    {
        float *pa = (float *)&horiz;
        float speed_cos = cos_table[256] * record.speed;
        float speed_sin = sin_table[256] * record.speed;

        pa[0] = vec.x;
        pa[1] = vec.y;
        pa[2] = vec.z;
        VU0_NORMALIZE_AT(pa);
        vec.x = pa[0];
        vec.y = pa[1];
        vec.z = pa[2];
        record.velocity.x = speed_cos * vec.x;
        record.velocity.y = speed_sin;
        record.velocity.z = speed_cos * vec.z;
    }
    if (((Actor *)creature)->attach)
        p = actor_target_position(((Actor *)creature)->attach);
    else
        p = &((Actor *)creature)->pos;
    horiz.x = p->x;
    horiz.y = p->y;
    horiz.z = p->z;
    matrix_copy(&matrix, ((Actor *)creature)->attach
        ? path_point_position(((Actor *)creature)->attach)
        : (void *)&((Actor *)creature)->right);
    shot = actor_create(KIND_AMMO, r->type, &horiz, &matrix, &record, (int)creature, 0);
    shot->model_scale = ((Actor *)creature)->model_scale;
    anim_copy_pose(((Actor *)creature)->anim, shot->anim);
    if (del)
        actor_delete((Actor *)creature);
    return shot;
}
