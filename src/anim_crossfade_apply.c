/* anim_crossfade_apply 0x19b360: blends the record's base and fade hierarchies into the live one by the crossfade weight (+0x40). */
#include "anim_hierarchy.h"

void anim_crossfade_apply(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (anim->instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    rw_keyframe_blend(rec->live, rec->base, rec->fade, anim->blend_weight);
}
