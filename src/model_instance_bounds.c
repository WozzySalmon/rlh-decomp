/* model_instance_bounds 0x1c1b80: UNCHECKED (match_check.py: NO MATCH, 26 words differ, ours 88 words, original 88; the order of the box's loads inside the size and centre blocks, and the register the 0.5f constant gets (f5 ours, f4 the original)).
 * Sets up an actor's model instance from the clump it was given (actor_build_model_instance passes
 * &actor->field_110 as `out`): measures the box of the clump's helper atomics (model_box_from_atomics) and, when
 * there is one, writes its size (sup - inf) to out +0x30 and its centre ((sup + inf) / 2) to out +0x10; adds the
 * clump to the collision world when it has a frame; sets anim->instance to 0 and anim->interp to the hierarchy of
 * the animation's frame 17 (0 when there is none); runs anim_clone_skin_cb over the atomics with the class flags
 * in anim->playing; returns the clump (verified from the words; roles inferred).
 * The empty asm naming `box` after the size stores is what makes the compiler read the box again for the centre: without it the loads are merged with the size's, while the original reloads them (a store through `out` may change the box). The named `frame` local is why the clump's frame is loaded before the collision-world test, as the original's is (in the first branch's delay slot); with ATOMIC_FRAME inline in the `if` the compiler loaded it after the test and the whole tail came out a word long. The named `half` is the 0.5f the compiler keeps in one register for the three multiplies. */
#include "mem.h"
#include "model.h"
#include "anim_hierarchy.h"
#include "collision.h"
#include "anim.h"
#include "anim_hierarchy_types.h"

void *model_instance_bounds(AnimState *anim, void *out_, void *clump, unsigned int class_flags)
{
    float *out = out_;
    RwBBox box;
    void *frame;

    mem_layer_push(12, 0);
    if (model_box_from_atomics(clump, &box)) {
        RwV3d *size = (RwV3d *)(out + 12);
        RwV3d *centre = (RwV3d *)(out + 4);
        float half = 0.5f;

        size->x = box.sup.x - box.inf.x;
        size->y = box.sup.y - box.inf.y;
        size->z = box.sup.z - box.inf.z;
        asm volatile("" : "+m"(box));
        centre->x = box.sup.x + box.inf.x;
        centre->y = box.sup.y + box.inf.y;
        centre->z = box.sup.z + box.inf.z;
        centre->x *= half;
        centre->y *= half;
        centre->z *= half;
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
