/* matanim_atomic_match_texture_cb 0x1502e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * RpClumpForAllAtomics callback: runs matanim_material_match_texture_cb over the materials of the atomic's
 * geometry (atomic +0x18) and returns the atomic (verified from the words). */
#include "matanim.h"
#include "renderware.h"

void *matanim_atomic_match_texture_cb(void *atomic, MatanimSearch *search)
{
    RpGeometryForAllMaterials(*(void **)((char *)atomic + 0x18), matanim_material_match_texture_cb, search);
    return atomic;
}
