/* anim_attach_skin 0x19b9b8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Finds the record's clump's (+4) first atomic with a skin hierarchy and builds the model's hierarchy record from
 * it (anim_attach_skin_to_hierarchy). */
#include "anim_hierarchy.h"
#include "anim.h"
#include "anim_hierarchy_types.h"


void anim_attach_skin(AnimState *anim, Hierarchy *hierarchy, void *frame, int from_atomic)
{
    void *atomic = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_skin_cb, &atomic);
    anim_attach_skin_to_hierarchy(atomic, hierarchy, frame, from_atomic);
}
