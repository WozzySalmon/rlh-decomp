/* anim_model_instance 0x1c1a48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, record is a
 * ModelRecord from model_records (clump +0x40, user_count +0x5c, start_record +0x74, so the address forms match),
 * the record statements are written record-then-clump-then-count, and the clump's frame is its own local, loaded
 * before the collision test (v0, not frame's s0)).
 * Makes an actor's model instance from model group `model`: gives the group its own clump the first time, clones
 * it, counts the user, sets up the frame-animation callbacks, adds it to the collision world, finds the animation
 * hierarchy and clones the skins (anim_clone_skin_cb, with class_flags in anim->playing meanwhile); returns the
 * clump. */
#include "mem.h"
#include "model.h"
#include "anim_hierarchy.h"
#include "collision.h"
#include "anim.h"
#include "anim_hierarchy_types.h"


void *anim_model_instance(AnimState *anim, int model, unsigned int class_flags)
{
    ModelRecord *record = &model_records[model];
    void *clump, *instance, *frame, *clump_frame;

    mem_layer_push(12, 0);
    clump = record->clump;
    if (!clump) {
        model_instance_copy(record, &model_records[1]);
        clump = RpClumpClone(record->clump);
        record->clump = clump;
    }
    instance = RpClumpClone(clump);
    anim->record = record->start_record;
    anim->clump = instance;
    record->user_count++;
    anim_setup_callbacks(anim);
    clump_frame = ATOMIC_FRAME(instance);            /* a clump's +4 is its frame (inferred) */
    if (collision_world && clump_frame)
        RpWorldAddClump(collision_world, instance);
    anim->playing = class_flags;
    anim->instance = 0;
    frame = anim_find_frame_by_id(anim, 17);
    if (frame)
        anim->interp = rw_frame_hanim_hierarchy(frame);
    else
        anim->interp = 0;
    RpClumpForAllAtomics(instance, (void *)anim_clone_skin_cb, anim);
    anim->playing = 0;
    if (anim->interp && !anim->instance)
        anim_attach_skin(anim, anim->interp, frame, 0);
    mem_layer_pop(12);
    return instance;
}
