/* anim_hierarchy 0x19b028: the skin hierarchy of the record's clump (+4), found by walking its atomics; 0 when none. */
#include "anim_hierarchy.h"

void *anim_find_hierarchy_cb(void *atomic, Hierarchy **out);   /* 0x19afe8 */

Hierarchy *anim_hierarchy(AnimState *anim)
{
    Hierarchy *found = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_hierarchy_cb, &found);
    return found;
}
