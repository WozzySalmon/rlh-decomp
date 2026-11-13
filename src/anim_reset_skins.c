/* anim_reset_skins 0x19dc80: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Updates the hierarchy matrices of every skinned atomic of a clump (anim_reset_skin_cb
 * does one, and its upper layer's when that is waiting). */
#include "anim_hierarchy_types.h"

void anim_reset_skins(void *clump)
{
    RpClumpForAllAtomics(clump, anim_reset_skin_cb, 0);
}
