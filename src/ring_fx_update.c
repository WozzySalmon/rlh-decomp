/* ring_fx_update 0x1d19e8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: an index
 * loop up over the four slots with the mask bit shifted at its end, each slot passed as &ring_fx_slots[i]; GCC
 * makes the slot pointer and the count-down itself; it was a forced match before, a count-down loop with an empty
 * compiler barrier before the call).
 * Advances each active ring-effect slot (mask bit set) by one step (verified). */
#include "screenfx.h"

OWN(0x410678, int ring_fx_mask);   /* screenfx.h names it; the original reaches it gp-relative, so it is this file's own */

void ring_fx_update(void)
{
    int i;
    int bit = 1;

    for (i = 0; i < 4; i++) {
        if (ring_fx_mask & bit)
            ring_fx_advance(&ring_fx_slots[i]);
        bit <<= 1;
    }
}
