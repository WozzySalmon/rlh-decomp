/* model_find_skin_cb 0x1c1d58: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * RpClumpForAllAtomics callback: stores the
 * atomic's skin in *out (0 when it has none); returns 0 (stop) when it has
 * one, else the atomic (go on). */
#include "model.h"

void *model_find_skin_cb(void *atomic, void **out)
{
    void *skin = RpSkinGeometryGetSkin(ATOMIC_GEOMETRY(atomic));

    *out = skin;
    return skin ? 0 : atomic;
}
