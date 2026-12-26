/* wave_draw_all 0x1867c0: Draws every active shockwave ring with render state 8 off, then turns it back on (verified).
 * The original has no return statement after the last call (verified: the disassembly).
 * Written this way to match: the active list is read before the state call and the function falls off the end, giving
 * the original's tail jump. */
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
