/* swarm_return 0x1448a0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the turn products and the VU0 normalise share one inline scratch slot, the component sums stay in the direction components registers, and the z product is stored after the aligned copys x store). The hive position pointer is pinned to $3: nothing else gave the original's v1 there (the ternary's result otherwise lands in the call's own v0, and then the load of hp->x is copied into the branch delay slot instead of the pointer being copied).
 * State 3 of a swarm member: flies back to its hive (verified from the disassembly; roles inferred). The target is the hive's position lifted by the member's scale (data +0x19c). When the member is within +0x1a0 of it the step returns 1. Otherwise it turns toward the target: the new facing is the unit vector of (10 x its own forward axis + the unit vector to the target), it moves along its old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* The VU0 length of *v through a 16-byte aligned scratch vector given by the caller (the original shares that slot with
 * the forward-axis copy); the scratch is reached through v0, which also takes the root's bits back (verified: the original does). */
#define VEC3_LENGTH(v, slot, r)                         \
    {                                                   \
        register RwV3d *t asm("$2") = &(slot);          \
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
            : "=f"(r) : "r"(t) : "$2", "memory");       \
    }

/* The turn products and the VU0 normalise are one inline body: the original's products and the normalise's
 * aligned copy share one 16-byte slot. The component sums are shaped by the float pins so each stays in the
 * direction component's register, and pz is split from the z store so that store lands after the copy's x store. */
static __inline__ void turn_and_normalize(RwV3d *vec, RwV3d *ax, RwV3d *dr)
{
    RwV3d prod __attribute__((aligned(16)));
    register RwV3d *t asm("$2");   /* nudge: the original's aligned copy's base */
    register float sx asm("$f3");  /* nudge: the original's sums stay in the direction components' registers */
    register float sy asm("$f4");
    register float sz asm("$f0");
    float pz;   /* the z product's value, stored after the aligned copy's x */

    t = &prod;
    prod.x = ax->x * 10.0f;
    prod.y = ax->y * 10.0f;
    pz = ax->z * 10.0f;
    sx = prod.x + dr->x;
    sy = prod.y + dr->y;
    sz = pz + dr->z;
    asm volatile("" : : "m"(prod));   /* nudge: keeps the products' stores */
    t->x = sx;
    asm volatile("" : : "m"(t->x));   /* nudge: keeps the copy's x store ahead of the z product's store */
    prod.z = pz;
    vec->x = sx;
    vec->y = sy;
    vec->z = sz;
    t->y = vec->y;
    t->z = vec->z;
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
        : : "r"(t) : "memory");
    vec->x = t->x;
    vec->y = t->y;
    vec->z = t->z;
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
    register RwV3d *hp asm("$3");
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
        turn_and_normalize(&turn, &axis, &dir);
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
