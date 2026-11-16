/* anim_attach_skin_to_hierarchy 0x19ba20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * hierarchy test is a single-exit if with the record's clear after it, and an empty asm scheduling barrier after
 * the flags store stops the compiler hoisting the bind call's argument copy, so the clear fills the annulled
 * branch delay slot (beql) and the store stays before the call).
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
        /* Scheduling barrier (emits nothing): without it the compiler hoists the first bind call's argument
         * copy above the flags store, which puts that copy in the call's delay slot instead of the store and
         * turns the hierarchy test into a plain beq (verified: with the barrier the branch is beql and the
         * record clear shares its annulled delay slot). */
        asm volatile("");
        rw_hanim_hierarchy_bind_frames(hierarchy);
        rec->base = hierarchy;
        rec->fade = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
        rec->live = RpHAnimHierarchyCreateFromHierarchy(hierarchy, flags, 0x24);
        RpHAnimFrameSetHierarchy(frame, rec->live);
        rw_hanim_hierarchy_bind_frames(rec->live);
        RpHAnimFrameSetHierarchy(frame, hierarchy);
        rec->live->unknown_34 = hierarchy->unknown_34;
    }
    rec->upper = 0;
}
