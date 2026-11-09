/* section_set_ambient_light 0x1e8888: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Finds the ambient light (RenderWare light subtype 2) of a section's world, gives it the colour `colour` scaled by
 * `intensity` (light_current_colour), and sets (swap) or clears its two low flag bits (verified: disassembly; the
 * roles of swap and the flag bits: inferred). */
#include "light.h"

void section_set_ambient_light(void *world, int swap, int colour, float intensity)
{
    RwV3d rgb;
    RwObject *light;
    int bits;

    light_current_colour(&rgb, colour, intensity);
    found_ambient_light = 0;
    RpWorldForAllLights(world, light_find_ambient_cb, 0);
    light = (RwObject *)found_ambient_light;
    if (light) {
        RpLightSetColor(light, &rgb);
        light = (RwObject *)found_ambient_light;
        bits = light->flags;
        if (swap)
            bits |= 3;
        else
            bits &= ~3;
        light->flags = bits;
    }
}
