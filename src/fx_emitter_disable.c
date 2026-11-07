/* fx_emitter_disable 0x1bdad8: clears the active word (+0x3c) of burst-emitter slot `index` when it is below 256. */
#include "fx.h"

void fx_emitter_disable(unsigned int index)
{
    if (index < 256)
        fx_emitters[index].active = 0;
}
