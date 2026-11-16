/* anim_hierarchy_reset 0x19b520: byte for byte the original's (match_check.py: MATCH, 2026-11-12, keeps the
 * hierarchy in a0, duplicates the null test in both arms, and writes the upper link out with the parent store
 * through a byte pointer).
 * Reattaches the model's base hierarchy to its skin and hangs the upper copy on it again. */
#include "anim_hierarchy.h"

void anim_hierarchy_reset(AnimState *anim)
{
    /* The original keeps the hierarchy in a0: the interp load lands in a0 and
     * the call's result is copied into it (verified: the words). Without the
     * pin GCC gives it v0 and cannot fill the branch's delay slot with the
     * load. */
    register Hierarchy *h asm("$4") = anim->interp;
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
    anim_attach_upper_hierarchy(anim, rec->base);
    /* anim_upper_link written out: the original's store of the parent goes
     * through a byte pointer, so its next read of rec->upper is a fresh load
     * (verified: the words load +0x0c again after the store, and the store
     * stays above the loads). */
    if (rec->upper) {
        base = rec->base;
        *(Hierarchy **)((char *)rec->upper + 0x50) = base;
        matrices = base->matrices;
        node_info = base->node_info;
        upper = rec->upper;
        rec->upper->matrices = matrices + upper->start_index * 64;
        rec->upper->node_info = node_info + upper->start_index * 16;
    }
}
