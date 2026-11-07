/* set_ambient_colour 0x152178: stores the global ambient colour and the refresh flag, unless the colour is locked (verified). */
#include "light.h"

void set_ambient_colour(int refresh, float red, float green, float blue)
{
    if (ambient_colour_locked == 0) {
        light_refresh_flag = refresh;
        room_ambient_colour[0] = red;
        room_ambient_colour[2] = blue;
        room_ambient_colour[1] = green;
    }
}
