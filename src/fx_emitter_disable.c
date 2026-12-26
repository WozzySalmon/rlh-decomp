/* fx_emitter_disable 0x1bdad8: Clears the stamp word (+0x3c, the burst's "in use" mark) of burst-emitter slot `index`
 * when it is below 256.
 * Written this way to match: the slot's address written as a pointer sum. */
#include "fx.h"
#include "burst.h"

void fx_emitter_disable(unsigned int index)
{
    if (index < 256)
        (particle_bursts + index)->stamp = 0;   /* nudge: the pointer form builds the address as the original does */
}
