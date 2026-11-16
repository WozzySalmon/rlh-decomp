/* wave_draw_all 0x1867c0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the active list
 * is read before the state call and the function falls off the end, giving the original's tail jump).
 * Draws every active shockwave ring with render state 8 off, then turns it back on (verified).
 * The original has no return statement after the last call (verified: the disassembly). */
#include "bolt.h"
#include "renderware.h"

int wave_draw_all(void)
{
    WaveRing *ring;

    ring = wave_system.active;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    while (ring != 0) {
        wave_draw(ring);
        ring = ring->next;
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}
