/* anim_hierarchy 0x19b028: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The skin hierarchy of the record's clump (+4), found by walking its atomics; 0 when none. */
#include "anim_hierarchy.h"
#include "anim_hierarchy_types.h"


Hierarchy *anim_hierarchy(AnimState *anim)
{
    Hierarchy *found = 0;

    RpClumpForAllAtomics(anim->clump, anim_find_hierarchy_cb, &found);
    return found;
}
