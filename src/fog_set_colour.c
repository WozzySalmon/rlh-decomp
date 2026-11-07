/* fog_set_colour 0x1d1950: stores the low three bytes of a packed colour as the fog colour. */
#include "screenfx.h"

void fog_set_colour(unsigned int packed)
{
    fog_colour[1] = packed >> 8;
    fog_colour[2] = packed >> 16;
    fog_colour[0] = packed;
}
