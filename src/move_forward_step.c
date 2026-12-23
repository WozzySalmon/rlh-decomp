/* move_forward_step 0x198748: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing
 * vector is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * Adds step x the actor's facing axis (the path point's, when attached) to its per-update velocity (+0xf0). delta is
 * declared before dir: the original's frame has them in that order. */
#include "npc.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec_scale(RwV3d *dst, const RwV3d *src, float s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void vec_add(RwV3d *dst, const RwV3d *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void move_forward_step(Actor *actor, float step)
{
    RwV3d delta;
    RwV3d dir;

    if (actor->attach)
        copy_vec3(&dir, &((RwMatrix *)path_point_position(actor->attach))->at);
    else
        copy_vec3(&dir, &actor->forward);
    vec_scale(&delta, &dir, step);
    vec_add(&actor->velocity, &delta);
}
