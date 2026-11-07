/* fx_emitter_disable 0x1bdad8: clears the stamp word (+0x3c, the burst's "in use" mark) of burst-emitter slot `index` when it is below 256. */
#include "fx.h"
#include "burst.h"

void fx_emitter_disable(unsigned int index)
{
    if (index < 256)
        particle_bursts[index].stamp = 0;
}
