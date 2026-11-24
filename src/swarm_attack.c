/* swarm_attack 0x144570: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 204 words, original 204;
 * vu0_norm's u_long128 buf lands at 176(sp) instead of reusing prod's 80(sp), so the frame is 16 bytes larger
 * (sp-256 vs sp-240); sharing 80(sp) drops prod.x's store).
 * State 2 of a swarm member: flies at its target (the actor in +0x27c) and returns 1 when it is done (verified
 * from the disassembly; roles inferred). It asks the target for its position (message 0x7e), builds the unit
 * direction to it and its length, and asks the controlled actor (message 0x71). When that answers 0 and the
 * target is within 1, it explodes (vermin_explode, size 1, damage the call's fifth argument +0x1a4), deletes
 * itself and returns 0. When the target is behind it (dot with its forward axis below 0) it returns 1. Otherwise
 * it turns toward the target as swarm_return does (new facing = unit vector of 10 x forward + direction), moves
 * along the old forward axis by its speed (+0x198) and returns 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

/* The VU0 length of *v through a 16-byte aligned scratch vector given by the caller (the original shares that
 * slot with the forward-axis copy). The asm leaves $2 off its clobber list: cfc2 writes v0 and the scratch
 * pointer takes v0 before it (observed in the generated code). */
#define VEC3_LENGTH(v, slot, r)                         \
    {                                                   \
        RwV3d *t = &(slot);                             \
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
            : "=f"(r) : "r"(t) : "memory");             \
    }

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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
     * every instruction, register and schedule, at the cost of a 16-byte larger frame (buf at 176(sp), not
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

int swarm_attack(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, tpos, dir;
    RwV3d axis __attribute__((aligned(16)));
    RwV3d face;
    RwV3d *p;
    int reply;
    float len;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    actor_send_message(((Vermin *)actor)->attack_target, actor, MSG_AIM_POINT, (int)&tpos, 0);
    dir.x = tpos.x - cur.x;
    dir.y = tpos.y - cur.y;
    dir.z = tpos.z - cur.z;
    VEC3_LENGTH(&dir, axis, len);
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    actor_send_message(controlled_actor, actor, MSG_IS_DOWN, (int)&reply, 0);
    if (reply == 0 && len <= 1.0f) {
        vermin_explode(1.0f, actor, *(int *)(d + 0x3c));
        actor_delete(actor);
        return 0;
    }
    if (actor->attach) {
        copy_vec3(&axis, &((RwMatrix *)path_point_position(actor->attach))->at);
    } else {
        copy_vec3(&axis, &actor->forward);
    }
    if (dir.x * axis.x + dir.y * axis.y + dir.z * axis.z < 0.0f)
        return 1;
    scale_add(&face, &axis, 10.0f, &dir);
    vu0_norm(&face);
    {
        RwMatrix mat;

        matrix_from_direction(&mat, &face);
        copy_vec3(&actor->right, &mat.right);
        actor->flags2 |= 0x40000;
        copy_vec3(&actor->up, &mat.up);
        copy_vec3(&actor->forward, &mat.at);
    }
    {
        float speed = *(float *)(d + 0x30);

        move_step(&cur, &axis, speed);
    }
    actor_set_body_position(actor, &cur);
    return 0;
}
