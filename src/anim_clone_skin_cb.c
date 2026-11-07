/* anim_clone_skin_cb 0x1c1968: atomic callback while a model is cloned (anim->playing holds the class flags then): sets or clears the atomic's collision flag, and for a skinned atomic keeps its skin in anim->instance, gives it the animation's hierarchy when it has none and attaches the skin; returns the atomic. */
#include "mem.h"
#include "model.h"
#include "anim_hierarchy.h"
#include "anim.h"
#include "anim_hierarchy_types.h"


void *anim_clone_skin_cb(void *atomic, AnimState *anim)
{
    void *skin;

    if (anim->playing) {
        if (ATOMIC_FLAGS(atomic) & ATOMIC_RENDER)
            ATOMIC_FLAGS(atomic) |= ATOMIC_COLLISION;
    } else {
        ATOMIC_FLAGS(atomic) &= 0xfe;
    }
    mem_layer_push(10, 0);
    skin = RpSkinGeometryGetSkin(ATOMIC_GEOMETRY(atomic));
    if (skin) {
        anim->instance = skin;
        if (!RpSkinAtomicGetHAnimHierarchy(atomic)) {
            if (anim->interp) {
                RpSkinAtomicSetHAnimHierarchy(atomic, anim->interp);
                rw_skin_atomic_set_pipeline_wrapper(atomic, 1);
            }
            anim_attach_skin_to_hierarchy(atomic, (Hierarchy *)skin, anim_find_frame_by_id(anim, 17), 1);
        }
    }
    mem_layer_pop(10);
    return atomic;
}
