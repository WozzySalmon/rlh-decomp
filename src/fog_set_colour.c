/* fog_set_colour 0x1d1950: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the low byte
 * stored second (decomp-permuter, 2026-11-13)).
 * Stores the low three bytes of a packed colour as the fog colour. */
#include "screenfx.h"

void fog_set_colour(unsigned int packed)
{
    fog_colour[1] = packed >> 8;
    fog_colour[0] = packed;
    fog_colour[2] = packed >> 16;
}
