/* impact_set_spray_colour 0x1c3090: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * colour is read back as bytes through a pointer to the argument (it lives in a stack slot), not shifted and
 * masked).
 * Stores a packed 0xAARRGGBB colour as the four floats red, green, blue, alpha of the next impact spray. */
#include "fx.h"

void impact_set_spray_colour(unsigned int colour)
{
    unsigned char *b = (unsigned char *)&colour;
    impact_spray_colour[0] = (float)b[2];
    impact_spray_colour[1] = (float)b[1];
    impact_spray_colour[2] = (float)b[0];
    impact_spray_colour[3] = (float)b[3];
}
