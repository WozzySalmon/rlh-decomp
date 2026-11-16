/* automap_load_floor_geometry 0x1666c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * For each of up to 11 floor model groups (interface groups 522 on, whose clump is 0 when the level has no such
 * floor), makes the next floor from the clump's geometry: its atomic and geometry, every mesh's material colour
 * painted into the vertex colours (automap_paint_vertices), every material whitened (automap_material_whiten), the
 * raw vertices from the geometry's first morph target; sets automap_loaded and counts the floor (verified:
 * disassembly; the port's note). */
#include "automap.h"
#include "anim.h"
#include "model.h"

OWN(0x40fbb0, int automap_loaded);

void automap_load_floor_geometry(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        if (model_records[522 + i].clump) {
            RpAtomic *atomic;
            RpGeometry *geometry;

            automap_floor_table.floor = &automap_floor_table.floors[i];
            atomic = model_find_geometry(model_records[522 + i].clump);
            automap_floor_table.floor->object = atomic;
            geometry = atomic->geometry;
            automap_floor_table.floor->geometry = (AutomapGeometry *)geometry;
            RpGeometryForAllMeshes(geometry, automap_paint_vertices, geometry);
            RpGeometryForAllMaterials(automap_floor_table.floor->geometry, automap_material_whiten, 0);
            automap_loaded = 1;
            automap_floor_table.floor_count++;
            automap_floor_table.floor->vertices = ((AutomapGeometryMorphs *)automap_floor_table.floor->geometry)->morph_targets->vertices;
        }
    }
}
