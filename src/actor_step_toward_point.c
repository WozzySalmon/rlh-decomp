/* actor_step_toward_point 0x198b50: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * direction, its unit vector and the step go through inline helpers, the unit vector maths.h's inline VU0 helper,
 * with its volatile scratch buffer).
 * Sets the actor's per-update movement (velocity, +0xf0) to speed along the unit
 * direction from the actor (or its attachment's position) to the point (verified shape; role inferred). The direction
 * block is the same one actor_turn_toward_point has. */
#include "npc.h"
#include "path.h"
#include "maths.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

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

/* o = b - a, worked out in a vector of its own. */
static __inline__ void direction_to(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d d;

    sub_vec3(&d, b, a);
    copy_vec3(o, &d);
}

/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    copy_vec3(o, &p);
}

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    sub_vec3(&d, point, me);
    vec3_normalize_inline(&d);
    set_scaled(&actor->velocity, &d, speed);
}
