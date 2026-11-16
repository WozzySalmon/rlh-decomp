/* anim_hierarchy_detach 0x19b478: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since h starts
 * as anim->interp (so the else's load goes to v1, not the branch's v0) and the one null test after the if/else is
 * shared, the early return kept in the no-instance arm; the four zero stores are written live, base, fade, upper
 * because the scheduler emits the last one first).
 * Destroys the hierarchy copies the record holds (live, fade, upper) and
 * clears the record's live, base, fade and upper words. With no hierarchy
 * found the original writes those four zero words through its uninitialised
 * record pointer, the caller's s0 (verified from the disassembly); the code
 * below keeps that path (open in C: rec is used uninitialised there). */
#include "anim_hierarchy.h"

void anim_hierarchy_detach(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (!anim->instance) {
        if (!h)
            return;
    } else {
        h = anim_hierarchy(anim);
    }
    if (h) {
        rec = anim_hierarchy_record_find(h);
        if (rec->live)
            RpHAnimHierarchyDestroy(rec->live);
        if (rec->fade)
            RpHAnimHierarchyDestroy(rec->fade);
        if (rec->upper)
            RpHAnimHierarchyDestroy(rec->upper);
    }
    rec->live = 0;
    rec->base = 0;
    rec->fade = 0;
    rec->upper = 0;
}
