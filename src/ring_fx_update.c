/* ring_fx_update 0x1d19e8: advances each active ring-effect slot (mask bit set) by one step. */
#include "screenfx.h"

void ring_fx_update(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (ring_fx_mask & (1 << i))
            ring_fx_advance(&ring_fx_slots[i]);
    }
}
