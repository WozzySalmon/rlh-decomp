/* weapon_lob_for_creature 0x14b888: UNCHECKED (match_check.py: NO MATCH, 69 words differ, ours 164 words, original
 * 164; the instruction set and its count are the original's, and every word from the muzzle actor's attach test to
 * the return is its word for word; what still differs is the order the compiler's scheduler puts the frame fill,
 * the unit vector and the velocity in).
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

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

/* The length of v on VU0 with the root left in v0 ($2) (verified). */
static inline float length_v0(RwV3d *v)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(v) : "$2", "memory");
    return r;
}

Actor *weapon_lob_for_creature(float life, float f13, float f14, Creature *creature, RwV3d *direction, int a2, int a3, int del)
{
    AmmoRecord record;
    char pad[0x30];                               /* the original's frame has 52 bytes here (open) */
    RwV3d *p, *pv;
    AmmoRecord *r = &record;
    RwV3d vec __attribute__((aligned(16)));
    RwV3d horiz __attribute__((aligned(16)));
    RwMatrix matrix;
    Actor *shot;
    float speed;

    memset(&record, 0, sizeof(record));
    vec.x = direction->x;
    record.f2c = f14;
    record.f30 = f13;
    pv = &vec;
    pv->y = direction->y;
    record.type = 124;
    record.shape = *(int *)((Actor *)creature)->anim;
    record.w20 = 4;
    pv->z = direction->z;
    record.w1c = a2;
    record.w34 = a3;
    record.range = 0;

    record.speed = length_v0(pv);
    *(float *)&record.w7c = rand_float_range(2.5f, 7.5f);
    vec.y = 0.0f;
    vec.z = direction->z;
    vec.x = direction->x;
    horiz.x = direction->x;
    horiz.y = vec.y;
    horiz.z = vec.z;
    *(float *)&record.life_seconds = life;
    record.flags = 0x80081;
    record.life_frames = (int)(life * 30.0f + 0.5f);
    record.trail = -1;
    unit_vector(&horiz);
    speed = record.speed;
    /* the velocity reads horiz through a pointer (the original's 4(s1) / 8(s1)); x is the same address, which the
       compiler folds into the stack slot */
    pv = &horiz;
    pv = &horiz;
    vec.x = pv->x;
    record.velocity.x = cos_table[256] * speed * pv->x;
    vec.y = pv->y;
    record.velocity.y = sin_table[256] * speed;
    vec.z = pv->z;
    record.velocity.z = cos_table[256] * speed * pv->z;
    if (((Actor *)creature)->attach)
        p = actor_target_position(((Actor *)creature)->attach);
    else
        p = &((Actor *)creature)->pos;
    horiz.x = p->x;
    horiz.y = p->y;
    horiz.z = p->z;
    matrix_copy(&matrix, ((Actor *)creature)->attach ? path_point_position(((Actor *)creature)->attach) : (void *)&((Actor *)creature)->right);
    shot = actor_create(KIND_AMMO, r->type, &horiz, &matrix, &record, (int)creature, 0);
    shot->model_scale = ((Actor *)creature)->model_scale;
    anim_copy_pose(((Actor *)creature)->anim, shot->anim);
    if (del)
        actor_delete((Actor *)creature);
    return shot;
}
