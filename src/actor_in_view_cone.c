/* actor_in_view_cone 0x1966b8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the forward
 * vector is copied whole by an inline helper in both arms of the attach test, and copied on by the same helper).
 * Whether `target` lies within a cone of `angle` degrees (full angle; 360 or more always passes) around the viewer's
 * forward axis, judged flat on the floor plane (by the cosine table, not acosf, as its sibling
 * actor_point_in_facing_cone). Outside the cone, *behind is set to 1 when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"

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

int actor_in_view_cone(Actor *viewer, Actor *target, float angle, int *behind)
{
    RwV3d direction, fwd;
    RwV3d forward;   /* the original re-reads these three words for the second copy */
    RwV3d *tp, *vp;
    float dot, cosv;

    if (angle >= 360.0f)
        return 1;
    if (viewer->attach)
        copy_vec3(&forward, &((RwMatrix *)path_point_position(viewer->attach))->at);
    else
        copy_vec3(&forward, &viewer->forward);
    copy_vec3(&fwd, &forward);
    tp = target->attach ? actor_target_position(target->attach) : &target->pos;
    vp = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
    sub_vec3(&direction, tp, vp);
    direction.y = 0.0f;      /* after the z difference, so the original's (dead) y store stays */
    vec3_normalize_unguarded(&direction);
    if (behind)
        *behind = 0;
    dot = direction.x * fwd.x + direction.y * fwd.y + direction.z * fwd.z;
    /* the clamp into its own variable, as a ternary: the original keeps the unclamped dot in its register for
     * both tests and moves the clamped value into another */
    cosv = dot < -1.0f ? -1.0f : (1.0f < dot ? 1.0f : dot);
    if (cos_table[(int)(angle * 0.5f * 2048.0f / 360.0f) & TURN_MASK] <= cosv)
        return 1;
    if (0.0f <= cosv && behind)
        *behind = 1;
    return 0;
}
