/* impact_set_spray_colour 0x1c3090: stores a packed 0xAARRGGBB colour as the four floats red, green, blue, alpha of the next impact spray. */
#include "fx.h"

void impact_set_spray_colour(unsigned int colour)
{
    impact_spray_colour[0] = (float)((colour >> 16) & 0xff);
    impact_spray_colour[1] = (float)((colour >> 8) & 0xff);
    impact_spray_colour[2] = (float)(colour & 0xff);
    impact_spray_colour[3] = (float)(colour >> 24);
}
