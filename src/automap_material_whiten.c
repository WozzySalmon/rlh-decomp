/* automap_material_whiten 0x164fa8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 19 words, original 19;
 * the specular and ambient stores stand the other way round: in the original's order, ambient = specular = diffuse,
 * our compiler gives the surface pointer and the 255 each other's registers; tried without a match: every order of
 * the stores, the zero in locals of its own, inline setters, a random search).
 * A RpGeometryForAllMaterials callback of the floor load: sets the material's
 * colour to white (255, 255, 255) keeping its alpha, and its ambient, specular and diffuse to 0; returns the
 * material (verified: disassembly and the port's note). */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    AutomapSurface *surface = &material->surface;
    AutomapColour colour;

    surface->specular = surface->ambient = surface->diffuse = 0.0f;
    colour.red = colour.green = colour.blue = 255;
    colour.alpha = material->colour.alpha;
    material->colour = colour;
    return material;
}
