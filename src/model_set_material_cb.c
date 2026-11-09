/* model_set_material_cb 0x1c2630: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * RpClumpForAllAtomics callback of actor_fx_pipeline_set: for an atomic with geometry attaches the effects pipeline with the setting in data, the skinned one when the atomic has an animation hierarchy; returns the atomic (verified from the words). */
#include "model.h"
#include "anim_hierarchy_types.h"

void *model_set_material_cb(void *atomic, void *data)
{
    if (ATOMIC_GEOMETRY(atomic)) {
        if (RpSkinAtomicGetHAnimHierarchy(atomic))
            fx_material_attach_skinned_pipeline(atomic, data);
        else
            fx_material_attach_pipeline(atomic, data);
    }
    return atomic;
}
