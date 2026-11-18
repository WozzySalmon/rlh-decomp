/* automap_material_whiten 0x164fa8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, pinned the
 * material pointer to a0 for the float stores, put the alpha load between the red and green stores).
 * A RpGeometryForAllMaterials callback of the floor load: sets the material's
 * colour to white (255, 255, 255) keeping its alpha, and its ambient, specular and diffuse to 0; returns the
 * material (verified: disassembly and the port's note). */
#include "automap.h"

void *automap_material_whiten(AutomapMaterial *material)
{
    /* nudge: pin the material pointer to a0 so the three float stores keep the original's order and registers. */
    register AutomapMaterial *arg asm("$4") = material;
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
