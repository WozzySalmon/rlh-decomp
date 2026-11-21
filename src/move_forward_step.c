/* move_forward_step 0x198748: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 45 words, original 45;
 * facing x in $f0 instead of $f1).
 * Adds step x the actor's facing axis (the path point's, when attached) to its per-update velocity (+0xf0).
 * `dir` and `delta` live in the frame (dir at sp+16, delta at sp+0) because their addresses are taken by the
 * inlined helpers, and delta is declared before dir: the original's frame is 80 bytes with those two slots in that
 * order. The facing x is read before the attached point is advanced to the axis, in each arm, and stored at once;
 * that gives the original's instruction order and the axis base in v0 without the old nudges. The velocity helper
 * takes &actor->velocity so its base is built once. The last three words are the x value in $f0 where the
 * original keeps it in $f1 (the load in both arms and its merged store), checked in match_check.py --show. */
#include "npc.h"

static __inline__ void vec_scale(RwV3d *dst, const RwV3d *src, float s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void vec_add(RwV3d *dst, const RwV3d *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void move_forward_step(Actor *actor, float step)
{
    RwV3d *axis;
    RwV3d delta;
    RwV3d dir;
    float fx;

    if (actor->attach) {
        RwV3d *pp = path_point_position(actor->attach);
        fx = ((float *)pp)[8];
        axis = (RwV3d *)((char *)pp + 0x20);
        dir.x = fx;
        dir.y = axis->y;
        dir.z = axis->z;
    } else {
        axis = &actor->forward;
        fx = axis->x;
        dir.x = fx;
        dir.y = axis->y;
        dir.z = axis->z;
    }
    vec_scale(&delta, &dir, step);
    vec_add(&actor->velocity, &delta);
}
