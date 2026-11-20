/* anim_attach_skin_to_hierarchy 0x19ba20: UNCHECKED (match_check.py: NO MATCH, 36 words differ, ours 55 words,
 * original 56; the scheduler moves the first bind call's argument copy above the flags store, so the hierarchy
 * test is a plain beq where the original has a beql sharing the record clear in its delay slot (one word shorter;
 * the record clear's place and the flags form don't change it); 2026-11-20: was a forced match, its empty asm
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the hierarchy test is a single-exit if
 * with the record's clear after it, and an empty asm scheduling barrier after the flags store stops the compiler
 * hoisting the bind call's argument copy, so the clear fills the annulled branch delay slot (beql) and the store
 * stays before the call.
 * Fills a free hierarchy record from a skin's hierarchy (the atomic's when `from_atomic`, else `hierarchy`): the
 * skin's own is the base, two copies are made (fade and live), the live one is set on `frame` and then the base
 * is; no upper copy. With no hierarchy the record's upper copy is cleared only. */
#include "anim_hierarchy.h"

void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic)
{
    HierarchyRecord *rec = anim_hierarchy_record_find(0);
    unsigned int flags;

    if (from_atomic)
        hierarchy = RpSkinAtomicGetHAnimHierarchy(atomic);
    if (hierarchy) {
        flags = hierarchy->flags | 0x1000;
        hierarchy->flags = flags;
        rw_hanim_hierarchy_bind_frames(hierarchy);
        rec->base = hierarchy;
        rec->fade = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
        rec->live = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
        RpHAnimFrameSetHierarchy(frame, rec->live);
        rw_hanim_hierarchy_bind_frames(rec->live);
        RpHAnimFrameSetHierarchy(frame, hierarchy);
        rec->live->frame = hierarchy->frame;
    }
    rec->upper = 0;
}
