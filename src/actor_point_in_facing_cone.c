/* actor_point_in_facing_cone 0x1968c0: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 117 words,
 * original 117; the facing x loads take $f3 where the original has $f1, and the three copy reloads go through a
 * pointer base register where the original uses sp+32/+36/+40).
 * Whether a point lies within a cone of `angle` degrees (full angle; 360 or
 * more always passes) around the actor's forward axis, flat on the floor
 * plane (the angle by acosf, not the cosine table). Outside, *behind is set
 * to 1 when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"
#include "system.h"

int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind)
{
    RwV3d direction, fwd;
    RwV3d forward;   /* the copied row is read back through f for fwd and the dot product */
    RwV3d *f, *vp;
    float dot, cosv;
    float fx, fy, fz;

    if (angle >= 360.0f)
        return 1;
    vp = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
    direction.x = point->x - vp->x;
    direction.y = point->y - vp->y;
    direction.z = point->z - vp->z;
    direction.y = 0.0f;
    vec3_normalize_unguarded(&direction);
    if (viewer->attach) {
        f = (RwV3d *)((char *)path_point_position(viewer->attach) + 0x20);
        fx = f->x;
    } else {
        f = &viewer->forward;
        fx = f->x;
    }
    forward.x = fx;
    forward.y = f->y;
    forward.z = f->z;
    f = &forward;   /* the original re-reads the stored row here, not the loaded registers */
    fx = f->x;
    fy = f->y;
    fz = f->z;
    fwd.x = fx;
    fwd.y = fy;
    fwd.z = fz;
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
