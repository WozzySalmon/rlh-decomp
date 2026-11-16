/* automap_material_whiten 0x164fa8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 19 words, original
 * 19; the three float stores: ours writes the ambient (12(a0)) first, then the specular and the diffuse, the
 * original the diffuse, the specular, then the ambient).
 * A RpGeometryForAllMaterials callback of the floor load: sets the material's colour to white (255, 255, 255)
 * keeping its alpha, and its ambient, specular and diffuse to 0; returns the material (verified: disassembly and
 * the port's note). */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    AutomapColour colour;
    AutomapSurface *surface = &material->surface;

    surface->specular = surface->diffuse = material->surface.ambient = 0.0f;
    colour.red = colour.green = colour.blue = 255;
    colour.alpha = material->colour.alpha;
    material->colour = colour;
    return material;
}
