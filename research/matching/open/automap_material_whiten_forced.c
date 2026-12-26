/* automap_material_whiten, nearstart: MATCHES (all 19 words), but only with two `volatile`s, so src/ keeps the plain C (2 words).
 * Why, from the scheduler's own listing (-fsched-verbose-9): the store of ambient must wait for the other two and come before
 * the read of alpha, in both passes. Two accesses at known different offsets from one register are never held in order, unless
 * both are volatile. A loop's end between them would do it too, but then the 255 and the return value could not stand before it,
 * as they do. So the original held them volatile in some way (inferred); how it was written is open. */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    volatile AutomapSurface *surface = &material->surface;
    AutomapColour colour;
    float zero = 0.0f;

    surface->diffuse = zero;
    surface->specular = zero;
    surface->ambient = zero;
    colour.red = colour.green = colour.blue = 255;
    colour.alpha = ((volatile AutomapMaterial *)material)->colour.alpha;
    material->colour = colour;
    return material;
}
