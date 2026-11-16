/* actor_in_view_cone 0x1966b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it is its
 * sibling actor_point_in_facing_cone's shape (the forward vector set in both arms of the attach test and volatile,
 * the dead y store kept by zeroing y after z, the clamp as a ternary into cosv, the x read pinned to f1) with the
 * target attach read made volatile so the scheduler leaves that load after the forward copies).
 * Whether `target` lies within a cone of
 * `angle` degrees (full angle; 360 or more always passes) around the
 * viewer's forward axis, judged flat on the floor plane (by the cosine
 * table, not acosf, as its sibling actor_point_in_facing_cone). Outside the
 * cone, *behind is set to 1 when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"

int actor_in_view_cone(float angle, Actor *viewer, Actor *target, int *behind)
{
    RwV3d direction, fwd;
    volatile RwV3d forward;   /* volatile: the original re-reads these three words for the second copy */
    RwV3d *f, *tp, *vp;
    void *att;
    float dot, cosv;
    register float fx asm("$f1");   /* nudge: the original's x read lands in $f1 */

    if (angle >= 360.0f)
        return 1;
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
    att = *(void * volatile *)&target->attach;   /* nudge: a plain read is scheduled up among the forward copies */
    if (att)
        tp = actor_target_position(att);
    else
        tp = &target->pos;
    vp = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
    direction.x = tp->x - vp->x;
    direction.y = tp->y - vp->y;
    direction.z = tp->z - vp->z;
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
