/* automap_material_whiten 0x164fa8: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 19 words, original 19; the surface pointer and the 255 swap registers (v1/a1), and the ambient store (12(a0)) comes after the colour bytes instead of before them). A RpGeometryForAllMaterials callback of the floor load: sets the material's colour to white (255, 255, 255) keeping its alpha, and its ambient, specular and diffuse to 0; returns the material (verified: disassembly and the port's note). */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    AutomapColour colour;
    AutomapSurface *surface = &material->surface;
    surface->diffuse = surface->specular = 0.0f;
    material->surface.ambient = 0.0f;
    colour.red = 255;
    colour.blue = 255;
    colour.alpha = material->colour.alpha;
    colour.green = 255;
    material->colour = colour;
    return material;
}
