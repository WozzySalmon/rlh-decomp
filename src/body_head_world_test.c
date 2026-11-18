/* body_head_world_test 0x1a7008: byte for byte the original's (match_check.py: MATCH, 2026-11-16, push.y and
 * push.z keep the original's registers and two empty asms keep its store order).
 * The post callback of a joint-sphere body. Takes the head joint's (node 1001)
 * world position; the offset from the body frame's position, scaled to a length of 0.1, moves a 0.15 sphere
 * through collision_sphere_world; the body's position (+0xc0) takes the push and the actor is flagged as moved
 * (verified). */
#include "collision.h"
#include "attach.h"

void body_head_world_test(Body *b)
{
    RwV3d joint;
    RwV3d offset;
    float dz;
    RwV3d probe;
    RwV3d *fp;
    float dx;
    float scale;
    RwV3d push;
    RwV3d *bp;
    float dy;
    /* push.y keeps $f3 and push.z keeps $f1, as in the original; two empty asms (one before the y store, one
       before push.z's load) keep its order, with b->pos.z read before the y store. */
    float pz;
    register float py asm("$f3");
    float vy;
    register float psz asm("$f1");

    if (!actor_joint_world_position(b->actor, 1001, &joint))
        return;
    fp = &b->frame->pos;
    dx = joint.x - b->frame->pos.x;
    dy = joint.y - fp->y;
    dz = joint.z - fp->z;
    offset.x = dx; offset.y = dy; offset.z = dz;
    scale = 0.1f / vu0_sqrt(dx * dx + dy * dy + dz * dz);
    push.x = scale * dx;
    push.y = scale * dy;
    push.z = scale * dz;
    probe.x = joint.x + push.x;
    probe.y = joint.y + push.y;
    probe.z = joint.z + push.z;
    collision_sphere_world(&probe, &push, 0.15f);
    bp = &b->pos;
    b->actor->flags |= ACTOR_MOVED;
    bp->x += push.x;
    py = push.y;
    vy = bp->y;
    vy = vy + py;
    asm volatile("" ::: "memory");
    pz = bp->z;
    bp->y = vy;
    asm volatile("" ::: "memory");
    psz = push.z;
    pz = pz + psz;
    bp->z = pz;
}
