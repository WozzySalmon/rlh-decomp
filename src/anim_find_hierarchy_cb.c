/* anim_find_hierarchy_cb 0x19afe8: RenderWare atomic callback: stores the atomic's skin hierarchy in *out and stops the walk (returns 0) when it has one; otherwise returns the atomic. */
#include "anim_hierarchy.h"

void *anim_find_hierarchy_cb(void *atomic, Hierarchy **out)
{
    Hierarchy *h = RpSkinAtomicGetHAnimHierarchy(atomic);

    if (!h)
        return atomic;
    *out = h;
    return 0;
}
