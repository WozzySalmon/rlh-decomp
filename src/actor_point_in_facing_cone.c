/* actor_point_in_facing_cone 0x1968c0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * forward vector is copied whole by an inline helper in both arms of the attach test, and copied on by the same
 * helper).
 * Whether a point lies within a cone of `angle` degrees (full angle; 360 or more always passes) around the actor's
 * forward axis, flat on the floor plane (the angle by acosf, not the cosine table). Outside, *behind is set to 1
 * when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"
#include "system.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind)
{
    RwV3d direction, fwd;
    RwV3d forward;   /* the copied row is read back through f for fwd and the dot product */
    RwV3d *vp;
    float dot, cosv;

    if (angle >= 360.0f)
        return 1;
    vp = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
    sub_vec3(&direction, point, vp);
    direction.y = 0.0f;
    vec3_normalize_unguarded(&direction);
    if (viewer->attach)
        copy_vec3(&forward, &((RwMatrix *)path_point_position(viewer->attach))->at);
    else
        copy_vec3(&forward, &viewer->forward);
    copy_vec3(&fwd, &forward);
    if (behind)
        *behind = 0;
    dot = direction.x * fwd.x + direction.y * fwd.y + direction.z * fwd.z;
    /* the clamp into its own variable, as a ternary: the original keeps the unclamped dot in its register for
     * both tests and moves the clamped value into another */
    cosv = dot < -1.0f ? -1.0f : (1.0f < dot ? 1.0f : dot);
    if (acosf(cosv) * 57.295776f <= angle * 0.5f)
        return 1;
    if (0.0f <= cosv && behind)
        *behind = 1;
    return 0;
}
