/* swarm_return 0x1448a0: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 188 words, original 188;
 * vu0_norm's u_long128 buf lands at 160(sp) instead of reusing prod's 80(sp), so the frame is 16 bytes larger
 * (sp-240 vs sp-224); sharing 80(sp) drops prod.x's store).
 * State 3 of a swarm member: flies back to its hive (verified from the disassembly; roles inferred). The target is the hive's position lifted by the member's scale (data +0x19c). When the member is within +0x1a0 of it the step returns 1. Otherwise it turns toward the target: the new facing is the unit vector of (10 x its own forward axis + the unit vector to the target), it moves along its old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* The VU0 length of *v through a 16-byte aligned scratch vector given by the caller (the original shares that slot with
 * the forward-axis copy). The asm leaves $2 off its clobber list: cfc2 writes v0 and the scratch pointer takes v0
 * before it (observed in the generated code). */
#define VEC3_LENGTH(v, slot, r)                         \
    {                                                   \
        RwV3d *t = &(slot);          \
        t->x = (v)->x;                                  \
        t->y = (v)->y;                                  \
        t->z = (v)->z;                                  \
        __asm__ __volatile__(                           \
            "lqc2 $vf5, 0(%1)\n\t"                      \
            "vmul.xyz $vf4, $vf5, $vf5\n\t"             \
            "vaddy.x $vf4, $vf4, $vf4\n\t"              \
            "vaddz.x $vf4, $vf4, $vf4\n\t"              \
            "vsqrt Q, $vf4x\n\t"                        \
            "vwaitq\n\t"                                \
            "cfc2 $2, $vi22\n\t"                        \
            "mtc1 $2, %0"                               \
            : "=f"(r) : "r"(t) : "memory");       \
    }

static __inline__ void scale_add(RwV3d *out, RwV3d *a, float s, RwV3d *b)
{
    RwV3d prod __attribute__((aligned(16)));

    prod.x = a->x * s;
    prod.y = a->y * s;
    prod.z = a->z * s;
    out->x = prod.x + b->x;
    out->y = prod.y + b->y;
    out->z = prod.z + b->z;
}

static __inline__ void vu0_norm(RwV3d *v)
{
    /* nudge: u_long128 keeps t[1]/t[2] register-based (4(v0)/8(v0)) and keeps prod.x's store alive, matching
     * every instruction, register and schedule, at the cost of a 16-byte larger frame (buf at 160(sp), not
     * 80(sp)). */
    u_long128 buf;
    float *t = (float *)&buf;

    t[0] = v->x;
    t[1] = v->y;
    t[2] = v->z;
    VU0_NORMALIZE_AT(t);
    v->x = t[0];
    v->y = t[1];
    v->z = t[2];
}

static __inline__ void move_step(RwV3d *pos, RwV3d *ax, float speed)
{
    RwV3d prod __attribute__((aligned(16)));

    prod.x = speed * ax->x;
    prod.y = speed * ax->y;
    prod.z = speed * ax->z;
    pos->x = pos->x + prod.x;
    pos->y = pos->y + prod.y;
    pos->z = pos->z + prod.z;
}

static __inline__ void copy_row(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int swarm_return(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, hive, dir;
    RwV3d axis __attribute__((aligned(16)));
    RwV3d turn;
    RwV3d *p;
    RwV3d *hp;
    RwV3d *fwd;
    Actor *owner;
    float len;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    owner = *(Actor **)(d + 0x24);
    hp = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    hive.x = hp->x;
    hive.y = hp->y;
    hive.z = hp->z;
    hive.y = hive.y + *(float *)(d + 0x34);
    dir.x = hive.x - cur.x;
    dir.y = hive.y - cur.y;
    dir.z = hive.z - cur.z;
    VEC3_LENGTH(&dir, axis, len);
    if (len < *(float *)(d + 0x38))
        return 1;
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    {

        if (actor->attach) {
            p = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            fwd = &actor->forward;
            axis.x = p->x; axis.y = p->y; axis.z = p->z;
        } else {
            fwd = &actor->forward;
            axis.x = fwd->x; axis.y = fwd->y; axis.z = fwd->z;
        }
        scale_add(&turn, &axis, 10.0f, &dir);
        vu0_norm(&turn);
        {
            RwMatrix mat;
            matrix_from_direction(&mat, &turn);

            copy_row(&actor->right, &mat.right);
            actor->flags2 |= 0x40000;
            copy_row(&actor->up, &mat.up);
            copy_row(&actor->forward, &mat.at);
        }
        {
            float speed = *(float *)(d + 0x30);

            move_step(&cur, &axis, speed);
        }
    }
    actor_set_body_position(actor, &cur);
    return 0;
}
