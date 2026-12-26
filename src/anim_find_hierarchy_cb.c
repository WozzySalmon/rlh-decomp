/* anim_find_hierarchy_cb 0x19afe8: RenderWare atomic callback: stores the atomic's skin hierarchy in *out and stops
 * the walk (returns 0) when it has one; otherwise returns the atomic.
 * Written this way to match: the two returns are one local result and a shared epilogue. */
#include "anim_hierarchy.h"

void *anim_find_hierarchy_cb(void *atomic, Hierarchy **out)
{
    Hierarchy *h = RpSkinAtomicGetHAnimHierarchy(atomic);
    void *result;

    if (h) {
        *out = h;
        result = 0;
    } else {
        result = atomic;
    }
    return result;
}
