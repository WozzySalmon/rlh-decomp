/* sway_apply_scope 0x19fab8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sways the mesh of the record found for `clump` and counts the tick (verified: disassembly). */
#include "sway.h"
#include "hud.h"

void sway_apply_scope(void *clump)
{
    SwayRecord *sway = sway_find(clump);

    if (sway) {
        sway_apply_to_mesh(clump, sway);
        sway->tick++;
    }
}
