/* beam_release 0x1c6d48: frees beam slot `handle` (below 32) by clearing its life. */
#include "fx.h"

void beam_release(int handle)
{
    if ((unsigned int)handle < 32)
        beams[handle].life = 0;
}
