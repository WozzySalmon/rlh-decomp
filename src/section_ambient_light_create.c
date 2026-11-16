/* section_ambient_light_create 0x1e8820: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * Creates an ambient RenderWare light (RpLightCreate(2)); when that works it
 * gives the light colour black (light_current_colour with colour 0, intensity 0), clears its flag byte (+2) and adds
 * it to the world `world` (verified: disassembly; the flag byte's role: open). */
#include "light.h"

void section_ambient_light_create(void *world)
{
    RwV3d rgb;
    RwObject *light;

    light = (RwObject *)RpLightCreate(2);
    if (light) {
        light_current_colour(&rgb, 0, 0.0f);
        RpLightSetColor(light, &rgb);
        light->flags = 0;
        RpWorldAddLight(world, light);
    }
}
