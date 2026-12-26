/* light_set_ambience_colour 0x1e93d0: When `light` is not 0, gives it the colour light_current_colour makes from
 * `colour` and `intensity`, each channel first scaled by room_ambient_colour (verified: disassembly;
 * ambience_set_current calls it with the fifth world light). */
#include "light.h"

void light_set_ambience_colour(void *light, int colour, float intensity)
{
    RwV3d rgb;

    if (light) {
        /* nudge: called as a function with no result, which is how the original calls it (light_current_colour
         * does return out) */
        ((void (*)(RwV3d *, int, float))light_current_colour)(&rgb, colour, intensity);
        rgb.x *= room_ambient_colour[0];
        rgb.y *= room_ambient_colour[1];
        rgb.z *= room_ambient_colour[2];
        RpLightSetColor(light, &rgb);
    }
}
