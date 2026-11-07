/* anim_attach_upper_hierarchy 0x19b0a0: sets `hierarchy` on the first skinned atomic of the record's clump (+4), if there is one. */
#include "anim_hierarchy.h"

void *anim_find_upper_cb(void *atomic, void **out);   /* 0x19b058 */

void anim_attach_upper_hierarchy(AnimState *anim, Hierarchy *hierarchy)
{
    void *atomic = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_upper_cb, &atomic);
    if (atomic)
        RpSkinAtomicSetHAnimHierarchy(atomic, hierarchy);
}
