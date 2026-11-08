/* wave_draw_all 0x1867c0: draws every active shockwave ring with render state 8 off, then turns it back on (verified). */
#include "bolt.h"
#include "renderware.h"

int wave_draw_all(void)
{
    WaveRing *ring;

    RwRenderStateSet(8, 0);
    for (ring = wave_system.active; ring != 0; ring = ring->next)
        wave_draw(ring);
    return RwRenderStateSet(8, 1);
}
