/* swarm_attack 0x144570: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the remaining
 * direction, dot and turn pins keep the original's float registers, the turn products and the VU0 normalise share
 * one scratch slot, and the row copies come from one file-local inline helper).
 * State 2 of a swarm member: flies at its target (the actor in +0x27c) and returns 1 when it is done (verified from the disassembly; roles inferred). It asks the target for its position (message 0x7e), builds the unit direction to it and its length, and asks the controlled actor (message 0x71). When that answers 0 and the target is within 1, it explodes (vermin_explode, size 1, damage the call's fifth argument +0x1a4), deletes itself and returns 0. When the target is behind it (dot with its forward axis below 0) it returns 1. Otherwise it turns toward the target as swarm_return does (new facing = unit vector of 10 x forward + direction), moves along the old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* The VU0 length of *v through a 16-byte aligned scratch vector given by the caller (the original shares that slot with
 * the forward-axis copy); the scratch is reached through v0, which also takes the root's bits back (verified: the original does). */
#define VEC3_LENGTH(v, slotp, r)                       \
    {                                                   \
        register RwV3d *t asm("$2") = (slotp);          \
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

static __inline__ void copy_row(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int swarm_attack(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, tpos, dir;
    RwV3d axis __attribute__((aligned(16)));
    RwV3d face;
    RwV3d prod __attribute__((aligned(16)));
    RwV3d *p;
    RwV3d *ap;
    int reply;
    float len;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    actor_send_message(((Vermin *)actor)->attack_target, actor, MSG_AIM_POINT, (int)&tpos, 0);
    {
        float tx;
        float ty;
        register float cx asm("$f3");   /* nudge: the original keeps cx in f3 */
        float cy;
        float cz;
        register float tz asm("$f0");   /* nudge: the original keeps tz in f0 */
        float dx;
        float dy;
        float dz;

        RwV3d *axisp = &axis;
        RwV3d *vp = axisp;
        cx = *(volatile float *)&cur.x; /* the original loads cur.x first */
        tx = tpos.x; ty = tpos.y;
        dx = tx - cx;
        cy = *(volatile float *)&cur.y;
        tz = tpos.z;
        cz = cur.z;
        asm volatile("" : : "f"(cz)); /* nudge: the original loads cur.z after the other coordinates */
        dy = ty - cy;
        *(volatile float *)&axisp->x = dx; /* the slot's x is stored before the z subtraction */
        dz = tz - cz;
        dir.x = dx; dir.y = dy;
        *(volatile float *)&dir.z = dz; /* the original stores dir.z after dir.x and dir.y */
        VEC3_LENGTH(&dir, vp, len);
    }
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    actor_send_message(controlled_actor, actor, MSG_IS_DOWN, (int)&reply, 0);
    asm volatile("" ::: "$3");   /* nudge: the original reads the reply into v0, not v1 */
    if (reply == 0 && len <= 1.0f) {
        vermin_explode(1.0f, actor, *(int *)(d + 0x3c));
        actor_delete(actor);
        return 0;
    }
    {
        RwMatrix mat;
        float dot;
        register float axsrc asm("$f1");   /* nudge: the original loads axis.x into f1 */
        float ax;
        float ddx;
        float ay;
        float ddy;

        if (actor->attach) {
            ap = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            axsrc = ap->x; axis.x = axsrc;
        } else {
            ap = &actor->forward;
            axsrc = ap->x; axis.x = axsrc;
        }
        axis.y = ap->y;
        axis.z = ap->z;
        asm volatile("" ::: "memory");   /* nudge: the original reloads the axis and dir from memory for the dot */
        ddx = dir.x; ax = axis.x;
        ddy = dir.y; ay = axis.y;
        dot = ddx * ax + ddy * ay + dir.z * axis.z;
        if (dot < 0.0f)
            return 1;
        {
            RwV3d *tv = &prod;
            float pz;
            float px;
            register float py asm("$f0");   /* nudge: the original keeps py in f0 */
            float fz;
            float fx;
            float fy;
            register float ten asm("$f0"); /* nudge: original's 10.0 constant and y product share f0 */

            ten = 10.0f;
            pz = axis.z * ten;
            px = axis.x * ten;
            py = axis.y * ten;
            *(volatile float *)&prod.z = pz; /* keep the product store before the sum */
            fz = pz + dir.z;
            fx = px + dir.x;
            *(volatile float *)&prod.x = px; /* keep the dead product store the original has */
            fy = py + dir.y;
            prod.y = py;
            face.z = fz; face.x = fx; face.y = fy;
            tv->x = face.x;
            tv->y = face.y;
            tv->z = face.z;
            boss_vu0_normalize_in_place(tv);
            face.x = tv->x; face.y = tv->y; face.z = tv->z;
        }
        matrix_from_direction(&mat, &face);
        copy_row(&actor->right, &mat.right);
        actor->flags2 |= 0x40000;
        copy_row(&actor->up, &mat.up);
        copy_row(&actor->forward, &mat.at);
        {
            float speed = *(float *)(d + 0x30);

            prod.x = speed * axis.x;
            prod.y = speed * axis.y;
            prod.z = speed * axis.z;
            cur.x = cur.x + prod.x;
            cur.y = cur.y + prod.y;
            cur.z = cur.z + prod.z;
        }
    }
    actor_set_body_position(actor, &cur);
    return 0;
}
