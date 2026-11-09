/* model_growth_cb 0x1c27e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * RpClumpForAllAtomics callback of model_apply_growth: for an atomic that has geometry and no animation hierarchy calls fx_static_attach(atomic, record); returns the atomic (verified from the words). */
#include "model.h"
#include "fx_static.h"
#include "anim_hierarchy_types.h"

void *model_growth_cb(void *atomic, void *record)
{
    if (ATOMIC_GEOMETRY(atomic)) {
        if (!RpSkinAtomicGetHAnimHierarchy(atomic))
            fx_static_attach(atomic, record);
    }
    return atomic;
}
