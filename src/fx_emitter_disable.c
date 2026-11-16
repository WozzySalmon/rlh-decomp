/* fx_emitter_disable 0x1bdad8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the slot's
 * address written as a pointer sum (decomp-permuter, 2026-11-13)).
 * Clears the stamp word (+0x3c, the burst's "in use" mark) of burst-emitter slot `index` when it is below 256. */
#include "fx.h"
#include "burst.h"

void fx_emitter_disable(unsigned int index)
{
    if (index < 256)
        (particle_bursts + index)->stamp = 0;   /* nudge: the pointer form builds the address as the original does */
}
