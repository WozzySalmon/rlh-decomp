/* actor_in_view_cone 0x1966b8: whether `target` lies within a cone of
 * `angle` degrees (full angle; 360 or more always passes) around the
 * viewer's forward axis, judged flat on the floor plane. Outside the cone,
 * *behind is set to 1 when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"

int actor_in_view_cone(float angle, Actor *viewer, Actor *target, int *behind)
{
    RwV3d direction, forward;
    RwV3d *f, *tp, *vp;
    float dot;

    if (angle >= 360.0f)
        return 1;
    f = &viewer->forward;
    if (viewer->attach)
        f = (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20);
    forward = *f;
    tp = &target->pos;
    if (target->attach)
        tp = actor_target_position(target->attach);
    vp = &viewer->pos;
    if (viewer->attach)
        vp = actor_target_position(viewer->attach);
    direction.x = tp->x - vp->x;
    direction.y = tp->y - vp->y;
    direction.y = 0.0f;
    direction.z = tp->z - vp->z;
    vec3_normalize_unguarded(&direction);
    if (behind)
        *behind = 0;
    dot = direction.x * forward.x + direction.y * forward.y + direction.z * forward.z;
    if (dot < -1.0f)
        dot = -1.0f;
    else if (1.0f < dot)
        dot = 1.0f;
    if (cos_table[(int)(angle * 0.5f * 2048.0f / 360.0f) & TURN_MASK] <= dot)
        return 1;
    if (0.0f <= dot && behind)
        *behind = 1;
    return 0;
}
