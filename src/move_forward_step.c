/* move_forward_step 0x198748: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 42 words, original 45;
 * the facing read keeps the vector's x in $f0 where the original has $f1 (the pattern of actor_aim_at_target), and
 * the scheduler starts the products before the y and z copies are done, where the original copies all three first
 * (3 words shorter); 2026-11-20: was a forced match, its register pin and empty asm dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the two frame vectors come from inlined helpers taking their addresses
 * (delta declared first, so dir is at sp+16), the facing axis's x is read in both arms of the attach test with one
 * merged store, a memory barrier keeps the three field copies ahead of the three products, and the velocity helper
 * takes &actor->velocity so its base is built once.
 * Adds step x the actor's facing axis (the path point's, when attached) to its
 * per-update velocity (+0xf0).
 * Matching: `dir` and `delta` live in the frame (dir at sp+16, delta at sp+0) because their addresses are taken by
 * the inlined helpers, and delta is declared before dir: the original's frame is 80 bytes with those two slots in
 * that order. The facing axis's x is read in both arms of the attach test and its store is the merged one after
 * them (the original's `lwc1 $f1,32(v0)` in the if arm, `lwc1 $f1,128(s0)` in the else arm, one `swc1 $f1,16(sp)`),
 * so it is written in both arms. The three field copies come before the three products (the original reloads
 * dir.x/y/z from sp+16..24 for them), hence the barrier; and the velocity's base is built once (the original's
 * `addiu v0,s0,240` with `4(v0)`/`8(v0)`), hence the helper taking `&actor->velocity`. */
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
        axis = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
        fx = axis->x;
    } else {
        axis = &actor->forward;
        fx = axis->x;
    }
    dir.x = fx;
    dir.y = axis->y;
    dir.z = axis->z;
    vec_scale(&delta, &dir, step);
    vec_add(&actor->velocity, &delta);
}
