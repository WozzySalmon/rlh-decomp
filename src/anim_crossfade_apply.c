/* anim_crossfade_apply 0x19b360: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * no-instance arm is written first (if (!anim->instance) with its own null return, else the call), which keeps the
 * interp load in the bne delay slot and the call block out of line, and h in a0).
 * Blends the record's base and fade hierarchies into the live one by the crossfade weight (+0x40). */
#include "anim_hierarchy.h"

void anim_crossfade_apply(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (!anim->instance) {
        if (!h)
            return;
    } else {
        h = anim_hierarchy(anim);
    }
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    rw_keyframe_blend(rec->live, rec->base, rec->fade, anim->blend_weight);
}

/* anim_upper_blend 0x19b3d8 (no export entry: the export folds it into anim_crossfade_apply's range, so it is
 * written here, right after it, and compared as part of it). anim_upper_weight's tail call: blends the live
 * hierarchy toward the upper-body copy by upper_weight, from the live one itself while a crossfade is on
 * (ANIM_CROSSFADE or ANIM_CROSSFADE_BIND), else from the base (verified from the words). */
void anim_upper_blend(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (!anim->instance) {
        if (!h)
            return;
    } else {
        h = anim_hierarchy(anim);
    }
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (anim->mode & (ANIM_CROSSFADE | ANIM_CROSSFADE_BIND)) {
        rw_interp_blend(rec->live, rec->live, rec->upper, anim->upper_weight);
        return;
    }
    rw_interp_blend(rec->live, rec->base, rec->upper, anim->upper_weight);
}
