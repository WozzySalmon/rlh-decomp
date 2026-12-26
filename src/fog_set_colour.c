/* fog_set_colour 0x1d1950: Stores the low three bytes of a packed colour as the fog colour.
 * Written this way to match: the low byte stored second. */
#include "screenfx.h"

void fog_set_colour(unsigned int packed)
{
    fog_colour[1] = packed >> 8;
    fog_colour[0] = packed;
    fog_colour[2] = packed >> 16;
}
