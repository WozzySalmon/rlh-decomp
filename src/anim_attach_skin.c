/* anim_attach_skin 0x19b9b8: finds the record's clump's (+4) first atomic with a skin hierarchy and builds the model's hierarchy record from it (anim_attach_skin_to_hierarchy). */
#include "anim_hierarchy.h"

void *anim_find_skin_cb(void *atomic, void **out);   /* 0x19b970 */
void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic);   /* 0x19ba20 */

void anim_attach_skin(AnimState *anim, Hierarchy *hierarchy, void *frame, int from_atomic)
{
    void *atomic = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_skin_cb, &atomic);
    anim_attach_skin_to_hierarchy(atomic, hierarchy, frame, from_atomic);
}
