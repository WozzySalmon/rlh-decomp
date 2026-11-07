/* anim_free_hierarchy 0x19bd28: detaches the record's hierarchy, then destroys the extra hierarchy at +0xc if there is one. */
#include "anim.h"

void anim_hierarchy_detach(AnimState *anim);   /* 0x19b478 */
void RpHAnimHierarchyDestroy(void *hierarchy);  /* 0x216718 */

void anim_free_hierarchy(AnimState *anim)
{
    anim_hierarchy_detach(anim);
    if (anim->interp)
        RpHAnimHierarchyDestroy(anim->interp);
}
