/* sway_free_screen 0x19fb08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the two arrays of the sway record found for `clump` and clears the record (verified: disassembly). */
#include "sway.h"
#include "system.h"
#include "save.h"

void sway_free_screen(void *clump)
{
    SwayRecord *sway = sway_find(clump);

    if (sway) {
        if (sway->weld) {
            mem_free_tracked(sway->weld);
            sway->weld = 0;
        }
        if (sway->last) {
            mem_free_tracked(sway->last);
            sway->last = 0;
        }
        memset(sway, 0, 52);
    }
}
