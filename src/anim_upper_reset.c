/* anim_upper_reset 0x19b5c8: anim_hierarchy_reset, skipped while the lower mode has bit 0x20 (crossfade bind). */
#include "anim_hierarchy.h"

void anim_upper_reset(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (anim->instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (anim->mode & ANIM_CROSSFADE_BIND)
        return;
    anim_attach_upper_hierarchy(anim, rec->base);
    anim_upper_link(rec, rec->base);
}
