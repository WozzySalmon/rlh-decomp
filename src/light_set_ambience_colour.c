/* light_set_ambience_colour 0x1e93d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/light_set_ambience_colour.c)).
 * When `light` is not 0, gives it the colour light_current_colour makes from
 * `colour` and `intensity`, each channel first scaled by room_ambient_colour (verified: disassembly; ambience_set_current
 * calls it with the fifth world light). Not byte for byte: 11 words differ, all the same code in another order (the original loads the
 * three scale factors with one base register in a different order and the base in v0, not v1). */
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
