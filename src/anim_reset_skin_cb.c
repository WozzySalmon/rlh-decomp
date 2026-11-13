/* anim_reset_skin_cb 0x19dc08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * RenderWare atomic callback of anim_reset_skins: updates a skinned atomic's hierarchy
 * matrices, and then its upper hierarchy's when that layer has one waiting. Returns the atomic when it has no skin
 * (the walk goes on), 0 otherwise (the walk stops). */
#include "anim_hierarchy_types.h"

void *anim_reset_skin_cb(void *atomic, void *data)
{
    Hierarchy *hierarchy;
    HierarchyRecord *record;

    if (RpSkinGeometryGetSkin(((RpAtomic *)atomic)->geometry) == 0)
        return atomic;
    hierarchy = RpSkinAtomicGetHAnimHierarchy(atomic);
    if (hierarchy == 0)
        return 0;
    RpHAnimHierarchyUpdateMatrices(hierarchy);
    record = anim_hierarchy_record_find(hierarchy);
    if (record->upper == 0)
        return 0;
    if (record->upper_pending == 0)
        return 0;
    RpHAnimHierarchyUpdateMatrices(record->upper);
    return 0;
}
