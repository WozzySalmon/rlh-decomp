/* anim_free_hierarchy 0x19bd28: Detaches the record's hierarchy, then destroys the extra hierarchy at +0xc if there is
 * one. */
#include "anim_hierarchy_types.h"


void anim_free_hierarchy(AnimState *anim)
{
    anim_hierarchy_detach(anim);
    if (anim->interp)
        RpHAnimHierarchyDestroy(anim->interp);
}
