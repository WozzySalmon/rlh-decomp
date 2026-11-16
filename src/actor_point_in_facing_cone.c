/* actor_point_in_facing_cone 0x1968c0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the
 * flat-floor zero comes after the z difference (so the dead y store stays), the forward vector is set in both arms
 * of the attach test and is volatile (the original re-reads it for the dot product), the acosf clamp is a nested
 * ternary into its own float, the constant is 57.295776f, and the x read is pinned to f1).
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
    volatile RwV3d forward;   /* volatile: the original re-reads these three words for the second copy */
    RwV3d *f, *vp;
    float dot, cosv;
    register float fx asm("$f1");   /* nudge: the original's x read lands in $f1 */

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
    fwd.x = forward.x;
    fwd.y = forward.y;
    fwd.z = forward.z;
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
