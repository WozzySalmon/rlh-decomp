/* actor_turn_full 0x18c8c0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the tail
 * (forward copy) is written in both arms so the compiler merges it, the vector copies are inline helpers with
 * pointer parameters, the facing vector shares the target quaternion's 16-byte slot, and the vector subtraction's
 * loads are in the original's order).
 * Turns the actor's whole orientation toward `point` (away: from it) by at most `step` radians. The target
 * orientation comes from actor_face_point_full; the angle between the current facing (the attachment's path point
 * +0x20 or the actor's forward) and the direction is compared with `step`: within it the target matrix is copied
 * in and 1 returned, else both orientations become quaternions and are slerped by step/angle (verified from the
 * disassembly). Writes the rows at actor+0x60/0x70/0x80. Returns 0 when actor_face_point_full fails. */
#include "npc.h"
#include "attach.h"

/* r = a - b. The six loads are written in this order because it gives the
 * original's instruction order (inferred; found by trying the orders). */
static __inline__ void v3sub(RwV3d *r, RwV3d *a, RwV3d *b)
{
    float ax = a->x;
    float bx = b->x;
    float ay = a->y;
    float az = a->z;
    float by = b->y;
    float bz = b->z;

    r->x = ax - bx;
    r->y = ay - by;
    r->z = az - bz;
}

/* *dst = *s, member by member (a struct assignment would use ldl/ldr). */
static __inline__ void v3copy(RwV3d *dst, RwV3d *s)
{
    dst->x = s->x;
    dst->y = s->y;
    dst->z = s->z;
}

int actor_turn_full(Actor *actor, RwV3d *point, int away, float step)
{
    RwV3d d;
    float q_target[4];   /* see F below */
    RwMatrix out;
    float q_cur[4], q_out[4];
    /* one 16-byte slot is both the facing vector F (before the turn) and the target quaternion (verified: both at sp+16) */
#define F (*(RwV3d *)q_target)
    RwV3d *src, *fp;
    float angle;
    RwMatrix *cur;

    v3sub(&d, point, &actor->pos);
    if (away) {
        F.x = -d.x;
        F.y = -d.y;
        F.z = -d.z;
        v3copy(&d, &F);
    }
    if (!actor_face_point_full(actor, &out, &d))
        return 0;
    if (actor->attach) {
        fp = &actor->forward;
        src = &((RwMatrix *)path_point_position(actor->attach))->at;
        v3copy(&F, src);
    } else {
        fp = &actor->forward;
        v3copy(&F, fp);
    }
    angle = vec3_angle_between(&F, &d);
    if (angle < step) {
        v3copy(&actor->right, &out.right);
        v3copy(&actor->up, &out.up);
        v3copy(&actor->forward, &out.at);
        return 1;
    }
    matrix_to_quat(&out, q_target);
    if (actor->attach)
        cur = (RwMatrix *)path_point_position(actor->attach);
    else
        cur = (RwMatrix *)&actor->right;
    matrix_to_quat(cur, q_cur);
    quat_slerp(q_cur, q_target, q_out, step / angle);
    quat_to_matrix(&out, q_out);
    v3copy(&actor->right, &out.right);
    v3copy(&actor->up, &out.up);
    v3copy(&actor->forward, &out.at);
    return 0;
}
