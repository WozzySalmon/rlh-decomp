/* body_head_world_test 0x1a7008: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the vectors
 * go through inline subtract, scale and add helpers).
 * The post callback of a joint-sphere body. Takes the head joint's (node 1001) world position; the offset from the
 * body frame's position, scaled to a length of 0.1, moves a 0.15 sphere through collision_sphere_world; the body's
 * position (+0xc0) takes the push and the actor is flagged as moved (verified). */
#include "collision.h"
#include "attach.h"

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void inc_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

void body_head_world_test(Body *b)
{
    RwV3d joint;
    RwV3d offset;
    RwV3d probe;
    RwV3d push;

    if (!actor_joint_world_position(b->actor, 1001, &joint))
        return;
    sub_vec3(&offset, &joint, &b->frame->pos);
    scale_vec3(&push, &offset, 0.1f / vu0_sqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z));
    add_vec3(&probe, &joint, &push);
    collision_sphere_world(&probe, &push, 0.15f);
    b->actor->flags |= ACTOR_MOVED;
    inc_vec3(&b->pos, &push);
}
