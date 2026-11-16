/* body_head_world_test 0x1a7008: the post callback of a joint-sphere body. Takes the head joint's (node 1001)
 * world position; the offset from the body frame's position, scaled to a length of 0.1, moves a 0.15 sphere
 * through collision_sphere_world; the body's position (+0xc0) takes the push and the actor is flagged as moved
 * (verified). */
#include "collision.h"
#include "attach.h"

void body_head_world_test(Body *b)
{
    RwV3d joint, offset, probe, push;
    float scale;

    if (!actor_joint_world_position(b->actor, 1001, &joint))
        return;
    offset.x = joint.x - b->frame->pos.x;
    offset.y = joint.y - b->frame->pos.y;
    offset.z = joint.z - b->frame->pos.z;
    scale = 0.1f / vu0_sqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    push.x = scale * offset.x;
    push.y = scale * offset.y;
    push.z = scale * offset.z;
    probe.x = joint.x + push.x;
    probe.y = joint.y + push.y;
    probe.z = joint.z + push.z;
    collision_sphere_world(&probe, &push, 0.15f);
    b->pos.x += push.x;
    b->pos.y += push.y;
    b->pos.z += push.z;
    b->actor->flags |= ACTOR_MOVED;
}
