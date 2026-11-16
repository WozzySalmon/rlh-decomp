/* ring_fx_clear 0x1d19b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the ring-effect mask and the four slots (4 x 0x160 bytes at ring_fx_slots; verified). */
#include "screenfx.h"
#include "system.h"

OWN(0x410678, int ring_fx_mask);

void ring_fx_clear(void)
{
    ring_fx_mask = 0;
    memset(ring_fx_slots, 0, 1408);
}
