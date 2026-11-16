/* ring_fx_update 0x1d19e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the loop counts
 * down over the slots with the bit shifted and the slot pointer stepped, and an empty compiler barrier before the
 * call keeps GCC 2.9's first scheduler from hoisting the two updates and the call's argument move above the test).
 * Advances each active ring-effect slot (mask bit set) by one step: the loop counts down over the four
 * slots, shifting the mask bit and stepping the slot pointer. The empty asm inside the `if` writes no
 * instruction; it is a compiler barrier, and without it the scheduler moves the loop's two updates and the
 * call's argument move above the test (verified: match_check). */
#include "screenfx.h"

OWN(0x410678, int ring_fx_mask);   /* screenfx.h names it; the original reaches it gp-relative, so it is this file's own */

void ring_fx_update(void)
{
    RingFx *slot = ring_fx_slots;
    int bit = 1;
    int i;

    for (i = 3; i >= 0; i--) {
        if (ring_fx_mask & bit) {
            asm volatile("" ::: "memory");
            ring_fx_advance(slot);
        }
        bit <<= 1;
        slot++;
    }
}
