/* actor_in_view_cone 0x1966b8: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 130 words, original 130;
 * the facing x keeps f2 where the original has f1, one extra address is built for the saved-vector pointer, and
 * its first word is forwarded instead of reloaded).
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
    forward.y = f->y;
    forward.x = fx;
    forward.z = f->z;
    /* reusing the source pointer for the saved vector makes GCC keep the three words in memory and reload
     * them for fwd, as the original does, without a volatile local */
    f = &forward;
    fwd.x = f->x;
    fwd.y = f->y;
    fwd.z = f->z;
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
