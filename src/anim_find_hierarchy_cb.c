/* anim_find_hierarchy_cb 0x19afe8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the two
 * returns are one local result and a shared epilogue).
 * RenderWare atomic callback: stores the atomic's skin hierarchy in *out and stops the walk (returns 0) when it
 * has one; otherwise returns the atomic. */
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
