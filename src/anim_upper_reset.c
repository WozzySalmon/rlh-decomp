/* anim_upper_reset 0x19b5c8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, written).
 * anim_hierarchy_reset, skipped while the lower mode has bit 0x20 (crossfade bind). */
#include "anim_hierarchy.h"

void anim_upper_reset(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    Hierarchy *base, *upper;
    char *node_info, *matrices;

    if (!anim->instance) {
        if (!h)
            return;
    } else {
        h = anim_hierarchy(anim);
    }
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (anim->mode & ANIM_CROSSFADE_BIND)
        return;
    anim_attach_upper_hierarchy(anim, rec->base);
    /* the upper hierarchy hangs on this one: its arrays start at its first node in the parent's */
    if (rec->upper) {
        base = rec->base;
        rec->upper->parent = base;
        matrices = base->matrices;
        node_info = base->node_info;
        upper = rec->upper;
        rec->upper->matrices = matrices + upper->start_index * 64;
        rec->upper->node_info = node_info + upper->start_index * 16;
    }
}
