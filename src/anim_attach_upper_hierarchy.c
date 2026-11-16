/* anim_attach_upper_hierarchy 0x19b0a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets `hierarchy` on the first skinned atomic of the record's clump (+4), if there is one. */
#include "anim_hierarchy.h"
#include "anim.h"


void anim_attach_upper_hierarchy(AnimState *anim, Hierarchy *hierarchy)
{
    void *atomic = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_upper_cb, &atomic);
    if (atomic)
        RpSkinAtomicSetHAnimHierarchy(atomic, hierarchy);
}
