/* model_instance_bounds 0x1c1b80: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the box size
 * and centre stores moved into a file-local inline helper called with the destination addresses at the call (not
 * through pointer locals), which gives the original's load order, reload and 0.5f register).
 * Sets up an actor's model instance from the clump it was given (actor_build_model_instance passes
 * &actor->body_shape as `out`): measures the box of the clump's helper atomics (model_box_from_atomics) and, when
 * there is one, writes its size (sup - inf) to out +0x30 and its centre ((sup + inf) / 2) to out +0x10; adds the
 * clump to the collision world when it has a frame; sets anim->instance to 0 and anim->interp to the hierarchy of
 * the animation's frame 17 (0 when there is none); runs anim_clone_skin_cb over the atomics with the class flags
 * in anim->playing; returns the clump (verified from the words; roles inferred).
 * The size and centre are written by a file-local inline helper that is passed the destination addresses at the
 * call, not through pointer locals: that call shape gives the original's order of box loads and stores, its reload
 * of the box after the size stores, and its 0.5f in $f4. The named `frame` local keeps the clump's frame load in
 * the collision-world test's delay slot, as in the original. */
#include "mem.h"
#include "model.h"
#include "anim_hierarchy.h"
#include "collision.h"
#include "anim.h"
#include "anim_hierarchy_types.h"

static __inline void store_size_centre(RwBBox *box, RwV3d *centre, RwV3d *size)
{
    size->x = box->sup.x - box->inf.x;
    size->y = box->sup.y - box->inf.y;
    size->z = box->sup.z - box->inf.z;
    centre->x = box->sup.x + box->inf.x;
    centre->y = box->sup.y + box->inf.y;
    centre->z = box->sup.z + box->inf.z;
    centre->x *= 0.5f;
    centre->y *= 0.5f;
    centre->z *= 0.5f;
}

void *model_instance_bounds(AnimState *anim, void *out_, void *clump, unsigned int class_flags)
{
    float *out = out_;
    RwBBox box;
    void *frame;

    mem_layer_push(12, 0);
    if (model_box_from_atomics(clump, &box)) {
        store_size_centre(&box, (RwV3d *)(out + 4), (RwV3d *)(out + 12));
    }
    frame = ATOMIC_FRAME(clump);
    if (collision_world && frame)
        RpWorldAddClump(collision_world, clump);
    anim->playing = class_flags;
    anim->instance = 0;
    frame = anim_find_frame_by_id(anim, 17);
    if (frame)
        anim->interp = rw_frame_hanim_hierarchy(frame);
    else
        anim->interp = 0;
    RpClumpForAllAtomics(clump, (void *)anim_clone_skin_cb, anim);
    anim->playing = 0;
    mem_layer_pop(12);
    return clump;
}
