/* anim_clone_skin_cb 0x1c1968: atomic callback while a model is cloned (anim->playing holds the class flags then): sets or clears the atomic's collision flag, and for a skinned atomic keeps its skin in anim->instance, gives it the animation's hierarchy when it has none and attaches the skin; returns the atomic. */
#include "model.h"
#include "anim_hierarchy.h"

void mem_layer_push(int layer, int a1);   /* 0x1bc7f0 */
void mem_layer_pop(int layer);            /* 0x1bc848 */
void *anim_find_frame_by_id(AnimState *anim, int id);   /* 0x19cf88 */
void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic);   /* 0x19ba20 */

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
