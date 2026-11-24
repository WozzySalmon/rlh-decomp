/* swarm_orbit 0x143e50: byte for byte the original's (match_check.py: MATCH).
 * State 0 of a swarm member: orbits its hive (verified from the disassembly; roles inferred; cousin of
 * vermin_state_orbit). The hive's position lifted by the member's scale (data +0x19c) is the centre; the height
 * band runs from centre.y - (a < 3 x scale ? a / 4 : scale x 0.75) to centre.y + a / 4, with a = +0x1a0. It steps
 * by swarm_orbit_offset (speed +0x198; the main axis is the forward axis, the side axis the negated right axis),
 * is pulled back to within a of the centre and clamped into the band, moves there, turns to face along its flat
 * step (matrix_from_direction) and sets flag 0x40000 in flags2. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void swarm_orbit(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, origin, hive, axis, side, off, dv;
    RwV3d dvq __attribute__((aligned(16)));   /* the original's VU0 length copy, between dv and pull */
    RwV3d pull;
    RwV3d *p;
    RwMatrix mat;
    float spd;
    float a, lo, hi, len, k;
    Actor *owner;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    origin.x = cur.x;
    origin.y = cur.y;
    origin.z = cur.z;
    owner = *(Actor **)(d + 0x24);
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    hive.x = p->x;
    hive.y = p->y;
    hive.z = p->z;
    hive.y += *(float *)(d + 0x34);
    a = *(float *)(d + 0x38);
    if (a < *(float *)(d + 0x34) * 3.0f)
        lo = hive.y - a * 0.25f;
    else
        lo = hive.y - *(float *)(d + 0x34) * 0.75f;
    hi = hive.y + a * 0.25f;
    if (actor->attach) {
        copy_vec3(&axis, &((RwMatrix *)path_point_position(actor->attach))->at);
    } else {
        copy_vec3(&axis, &actor->forward);
    }
    if (actor->attach) {
        neg_vec3(&side, &((RwMatrix *)path_point_position(actor->attach))->right);
    } else {
        neg_vec3(&side, &actor->right);
    }
    spd = *(float *)(d + 0x30);
    swarm_orbit_offset(&off, &axis, &side, (float *)(d + 0x28), (float *)(d + 0x2c), &spd);
    cur.x = cur.x + off.x;
    cur.y = cur.y + off.y;
    cur.z = cur.z + off.z;
    dv.x = cur.x - hive.x;
    dv.y = cur.y - hive.y;
    dv.z = cur.z - hive.z;
    {
        RwV3d *q = &dvq;
        int t;

        q->x = dv.x; q->y = dv.y; q->z = dv.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%1)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 %1, $vi22\n\t"
            "mtc1 %1, %0"
            : "=f"(len), "=r"(t) : "1"(q) : "memory");
    }
    if (a < len) {
        k = a / len;
        pull.x = k * dv.x; pull.y = k * dv.y; pull.z = k * dv.z;
        dvq.x = hive.x + pull.x;
        dvq.y = hive.y + pull.y;
        dvq.z = hive.z + pull.z;
        cur.z = hive.z + pull.z;
        cur.x = hive.x + pull.x;
        cur.y = hive.y + pull.y;
    }
    if (cur.y < lo)
        cur.y = lo;
    else if (hi < cur.y)
        cur.y = hi;
    actor->flags2 |= 0x40000;
    actor_set_body_position(actor, &cur);
    {
        float dx = cur.x - origin.x;
        float dz = cur.z - origin.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        axis.x = dx / l;
        axis.y = 0.0f;
        axis.z = dz / l;
    }
    matrix_from_direction(&mat, &axis);
    copy_vec3(&actor->right, &mat.right);
    copy_vec3(&actor->up, &mat.up);
    copy_vec3(&actor->forward, &mat.at);
}
