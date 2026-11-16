/* automap_restore_vertex_colours 0x167528: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * When the automap is loaded, for each floor: locks the geometry (mode 8), copies the floor's saved vertex colours
 * back over the geometry's colours (if it has any), unlocks (verified: disassembly). The original indexes the
 * floor table afresh each time (a cached floor pointer changes the registers). */
#include "automap.h"
#include "save.h"

OWN(0x40fbb0, int automap_loaded);

void automap_restore_vertex_colours(void)
{
    int i;

    if (automap_loaded) {
        for (i = 0; i < automap_floor_table.floor_count; i++) {
            unsigned char (*colours)[4] = automap_floor_table.floors[i].geometry->colours;

            if (RpGeometryLock(automap_floor_table.floors[i].geometry, 8)) {
                if (colours)
                    memcpy(colours, *(void **)automap_floor_table.floors[i].saved_colours, automap_floor_table.floors[i].vertex_count * 4);
            }
            RpGeometryUnlock(automap_floor_table.floors[i].geometry);
        }
    }
}
