/* anim_model_instance 0x1c1a48: makes an actor's model instance from model group `model`: gives the group its own clump the first time, clones it, counts the user, sets up the frame-animation callbacks, adds it to the collision world, finds the animation hierarchy and clones the skins (anim_clone_skin_cb, with class_flags in anim->playing meanwhile); returns the clump. */
#include "model.h"
#include "anim_hierarchy.h"
#include "collision.h"

void mem_layer_push(int layer, int a1);   /* 0x1bc7f0 */
void mem_layer_pop(int layer);            /* 0x1bc848 */
void *anim_find_frame_by_id(AnimState *anim, int id);   /* 0x19cf88 */
int anim_setup_callbacks(AnimState *anim);               /* 0x19cbc0 */
void anim_attach_skin(AnimState *anim, Hierarchy *hierarchy, void *frame, int from_atomic);   /* 0x19b9b8 */

void *anim_model_instance(AnimState *anim, int model, unsigned int class_flags)
{
    ModelGroup *group = &model_groups[model];
    void *clump, *instance, *frame;

    mem_layer_push(12, 0);
    clump = group->clump;
    if (!clump) {
        model_instance_copy(MODEL_RECORD(model), MODEL_RECORD(1));
        clump = RpClumpClone(group->clump);
        group->clump = clump;
    }
    instance = RpClumpClone(clump);
    anim->clump = instance;
    anim->record = group->start_record;
    group->user_count++;
    anim_setup_callbacks(anim);
    if (collision_world && ATOMIC_FRAME(instance))   /* a clump's +4 is its frame (inferred) */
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
