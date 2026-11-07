/* anim_attach_skin_to_hierarchy 0x19ba20: fills a free hierarchy record from a skin's hierarchy (the atomic's when `from_atomic`, else `hierarchy`): the skin's own is the base, two copies are made (fade and live), the live one is set on `frame` and then the base is; no upper copy. With no hierarchy the record's upper copy is cleared only. */
#include "anim_hierarchy.h"

void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic)
{
    HierarchyRecord *rec = anim_hierarchy_record_find(0);
    unsigned int flags;

    if (from_atomic)
        hierarchy = RpSkinAtomicGetHAnimHierarchy(atomic);
    if (!hierarchy) {
        rec->upper = 0;
        return;
    }
    flags = hierarchy->flags | 0x1000;
    hierarchy->flags = flags;
    rw_hanim_hierarchy_bind_frames(hierarchy);
    rec->base = hierarchy;
    rec->fade = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
    rec->live = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
    RpHAnimFrameSetHierarchy(frame, rec->live);
    rw_hanim_hierarchy_bind_frames(rec->live);
    RpHAnimFrameSetHierarchy(frame, hierarchy);
    rec->live->unknown_34 = hierarchy->unknown_34;
    rec->upper = 0;
}
