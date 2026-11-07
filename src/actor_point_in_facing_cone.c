/* actor_point_in_facing_cone 0x1968c0: whether a point lies within a cone
 * of `angle` degrees (full angle; 360 or more always passes) around the
 * actor's forward axis, flat on the floor plane (the angle by acosf, not
 * the cosine table). Outside, *behind is set to 1 when the dot product is
 * not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"
#include "system.h"

int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind)
{
    RwV3d direction, forward;
    RwV3d *f, *vp;
    float dot;

    if (angle >= 360.0f)
        return 1;
    vp = &viewer->pos;
    if (viewer->attach)
        vp = actor_target_position(viewer->attach);
    direction.x = point->x - vp->x;
    direction.y = point->y - vp->y;
    direction.y = 0.0f;
    direction.z = point->z - vp->z;
    vec3_normalize_unguarded(&direction);
    f = &viewer->forward;
    if (viewer->attach)
        f = (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20);
    forward = *f;
    if (behind)
        *behind = 0;
    dot = direction.x * forward.x + direction.y * forward.y + direction.z * forward.z;
    if (dot < -1.0f)
        dot = -1.0f;
    else if (1.0f < dot)
        dot = 1.0f;
    if (acosf(dot) * 57.29578f <= angle * 0.5f)
        return 1;
    if (0.0f <= dot && behind)
        *behind = 1;
    return 0;
}
