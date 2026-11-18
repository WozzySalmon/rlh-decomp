/* automap_paint_vertices 0x164ff8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; the export's
 * range runs 5 words further: the second callback it merged in, 0x1650c8, not this function).
 * A RpGeometryForAllMeshes callback: locks the geometry and, if it has vertex colours, writes the mesh's material
 * colour (red, green, blue) into the colour of every vertex the mesh indexes; unlocks (only when it has vertex
 * colours: the original skips the unlock otherwise; verified) and returns the mesh (disassembly; the port's note).
 * The export's range also holds a second callback at 0x1650c8 (adds 1 to the int its third argument points to,
 * returns the mesh; verified), which this file does not replace. */
#include "automap.h"

AutomapPart *automap_paint_vertices(AutomapPart *mesh, int unused, AutomapGeometry *geometry)
{
    unsigned char *colour;
    unsigned char (*colours)[4];
    int i;

    RpGeometryLock(geometry, 8);
    colour = (unsigned char *)&((RpMaterial *)mesh->material)->color;
    colours = geometry->colours;
    if (colours) {
        for (i = 0; i < mesh->count; i++) {
            colours[mesh->indices[i]][0] = colour[0];
            colours[mesh->indices[i]][1] = colour[1];
            colours[mesh->indices[i]][2] = colour[2];
        }
        RpGeometryUnlock(geometry);
    }
    return mesh;
}

/* automap_mesh_count 0x1650c8 (no export entry: in automap_paint_vertices' range): counts the meshes it is
 * called for in *count and returns the mesh, so the walk goes on (verified from the words). */
AutomapPart *automap_mesh_count(AutomapPart *mesh, int unused, int *count)
{
    *count += 1;
    return mesh;
}
