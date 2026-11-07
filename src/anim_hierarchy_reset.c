/* anim_hierarchy_reset 0x19b520: reattaches the model's base hierarchy to its skin and hangs the upper copy on it again. */
#include "anim_hierarchy.h"

void anim_hierarchy_reset(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (anim->instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    anim_attach_upper_hierarchy(anim, rec->base);
    anim_upper_link(rec, rec->base);
}
