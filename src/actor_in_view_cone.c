/* actor_in_view_cone 0x1966b8: UNCHECKED (match_check.py: NO MATCH, 109 words differ, ours 127 words, original
 * 130; the facing read keeps x in $f2 where the original has $f1 (the pattern of actor_aim_at_target), the forward
 * vector's second copy is forwarded where the original reads the words again, and the target's attachment read
 * moves up among the copies; 2026-11-20: was a forced match, its register pin, volatile local and a volatile cast
 * dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: it is its sibling actor_point_in_facing_cone's shape (the
 * forward vector set in both arms of the attach test and volatile, the dead y store kept by zeroing y after z, the
 * clamp as a ternary into cosv, the x read pinned to f1) with the target attach read made volatile so the
 * scheduler leaves that load after the forward copies.
 * Whether `target` lies within a cone of
 * `angle` degrees (full angle; 360 or more always passes) around the
 * viewer's forward axis, judged flat on the floor plane (by the cosine
 * table, not acosf, as its sibling actor_point_in_facing_cone). Outside the
 * cone, *behind is set to 1 when the dot product is not negative. */
#include "cone.h"
#include "attach.h"
#include "creature.h"
#include "maths.h"

int actor_in_view_cone(Actor *viewer, Actor *target, float angle, int *behind)
{
    RwV3d direction, fwd;
    RwV3d forward;   /* the original re-reads these three words for the second copy */
    RwV3d *f, *tp, *vp;
    void *att;
    float dot, cosv;
    float fx;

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
    att = target->attach;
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
