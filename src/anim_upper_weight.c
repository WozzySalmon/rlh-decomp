/* anim_upper_weight 0x19bb70: with an upper layer on (upper mode 0x110), sets the upper blend weight (+0x6c) to
 * counter / 4 while fading in (bit 0x10) or (4 - counter) / 4 fading out, and blends. Also holds anim_upper_blend
 * 0x19b3d8 (the export folds it into anim_crossfade_apply; the tail jump goes to it): blends the live hierarchy
 * from the base (or from itself when lower mode has 0x30) and the upper copy by +0x6c. */
#include "anim_hierarchy.h"

void anim_upper_blend(AnimState *anim);   /* 0x19b3d8 */

void anim_upper_weight(AnimState *anim)
{
    unsigned int upper_mode = anim->upper_mode;

    if (!(upper_mode & ANIM_UPPER_BLEND))
        return;
    if (upper_mode & ANIM_CROSSFADE)
        anim->upper_weight = 0.25f * (float)anim->upper_frame;
    else
        anim->upper_weight = (4.0f - (float)anim->upper_frame) * 0.25f;
    anim_upper_blend(anim);
}

void anim_upper_blend(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (anim->instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (anim->mode & (ANIM_CROSSFADE | ANIM_CROSSFADE_BIND))
        rw_interp_blend(rec->live, rec->live, rec->upper, anim->upper_weight);
    else
        rw_interp_blend(rec->live, rec->base, rec->upper, anim->upper_weight);
}
