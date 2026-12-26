/* beam_active 0x1c6d70: Tells whether beam slot `handle` (below 32) is in use: its life is above zero (verified from
 * the words). */
#include "fx.h"

int beam_active(int handle)
{
    int active;

    active = 0;
    if ((unsigned int)handle < 33)
        active = ((Beam *)((char *)beams + handle * sizeof(Beam)))->life > 0;
    return active;
}
