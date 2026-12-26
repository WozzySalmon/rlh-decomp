/* beam_release 0x1c6d48: Frees beam slot `handle` (below 32) by clearing its life.
 * Written this way to match: the slot pointer in a local after an early return: the address sum then lands in the
 * index's register, as the original's sw does. */
#include "fx.h"

void beam_release(int handle)
{
    Beam *b;

    if ((unsigned int)handle >= 32)
        return;
    b = &beams[handle];
    b->life = 0;
}
