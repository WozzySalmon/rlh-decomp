/* automap_material_whiten 0x164fa8: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 19 words, original
 * 19; the surface pointer and the 255 swap registers (ours a1 and v1, the original v1 and a1), so the colour bytes
 * are stored in another order; no order of the four colour statements changes it; 2026-11-20: was a forced match,
 * its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: pinned the material
 * pointer to a0 for the float stores, put the alpha load between the red and green stores.
 * A RpGeometryForAllMaterials callback of the floor load: sets the material's
 * colour to white (255, 255, 255) keeping its alpha, and its ambient, specular and diffuse to 0; returns the
 * material (verified: disassembly and the port's note). */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    AutomapMaterial *arg = material;
    AutomapColour colour;
    AutomapSurface *surface = &arg->surface;

    surface->ambient = surface->diffuse = surface->specular = 0.0f;
    colour.red = 255;
    colour.alpha = arg->colour.alpha;   /* the load between red and green keeps the byte stores in order */
    colour.green = 255;
    colour.blue = 255;
    arg->colour = colour;
    return material;
}
