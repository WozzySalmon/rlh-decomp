/* swarm_attack 0x144570: UNCHECKED (match_check.py: NO MATCH, 121 words differ, ours 202 words, original 204;
 * without them the registers and the order of the loads and stores differ from +0x6c on (not looked into further:
 * a large difference, left for the matching pass); 2026-11-20: was a forced match, its six register pins, three
 * empty asms and six volatile casts dropped by the owner's rule of 2026-11-19). The forced match's notes: the remaining direction, dot
 * and turn pins keep the original's float registers, the turn products and the VU0 normalise share one scratch
 * slot, and the row copies come from one file-local inline helper.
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
        RwV3d *t = (slotp);          \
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
        float cx;
        float cy;
        float cz;
        float tz;
        float dx;
        float dy;
        float dz;

        RwV3d *axisp = &axis;
        RwV3d *vp = axisp;
        cx = *(float *)&cur.x; /* the original loads cur.x first */
        tx = tpos.x; ty = tpos.y;
        dx = tx - cx;
        cy = *(float *)&cur.y;
        tz = tpos.z;
        cz = cur.z;
        dy = ty - cy;
        *(float *)&axisp->x = dx; /* the slot's x is stored before the z subtraction */
        dz = tz - cz;
        dir.x = dx; dir.y = dy;
        *(float *)&dir.z = dz; /* the original stores dir.z after dir.x and dir.y */
        VEC3_LENGTH(&dir, vp, len);
    }
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    actor_send_message(controlled_actor, actor, MSG_IS_DOWN, (int)&reply, 0);
    if (reply == 0 && len <= 1.0f) {
        vermin_explode(1.0f, actor, *(int *)(d + 0x3c));
        actor_delete(actor);
        return 0;
    }
    {
        RwMatrix mat;
        float dot;
        float axsrc;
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
        ddx = dir.x; ax = axis.x;
        ddy = dir.y; ay = axis.y;
        dot = ddx * ax + ddy * ay + dir.z * axis.z;
        if (dot < 0.0f)
            return 1;
        {
            RwV3d *tv = &prod;
            float pz;
            float px;
            float py;
            float fz;
            float fx;
            float fy;
            float ten;

            ten = 10.0f;
            pz = axis.z * ten;
            px = axis.x * ten;
            py = axis.y * ten;
            *(float *)&prod.z = pz; /* keep the product store before the sum */
            fz = pz + dir.z;
            fx = px + dir.x;
            *(float *)&prod.x = px; /* keep the dead product store the original has */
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
