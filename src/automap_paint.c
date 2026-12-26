/* automap_paint 0x165440: It returns RpGeometryUnlock's result (automap.h: void *), which gives the original's jal and
 * jr ra at the end (inferred; its callers don't read it). When the floor has geometry whose vertex colours can be
 * locked, colours every explored vertex blue (0, 0, 200, 255), prints how many, and unlocks, returning the unlock's
 * result (inferred from the call's form).
 * Written this way to match: with the bit written as the remainder: 1 << (n % 32). */
#include "automap.h"
#include "system.h"

void *automap_paint(void)
{
    AutomapGeometry *geometry = automap_floor_table.floor->geometry;
    unsigned char (*colours)[4];
    int n, i;

    if (geometry == 0)
        return;
    colours = geometry->colours;
    if (colours == 0)
        return;
    n = 0;
    if (RpGeometryLock(geometry, 8) == 0)
        return;
    for (i = 0; i < automap_floor_table.floor->vertex_count; i++) {
        if (automap_floor_table.floor->explored[i / 32] & (1 << (i % 32))) {
            colours[i][0] = 0;
            colours[i][1] = 0;
            colours[i][2] = 200;
            colours[i][3] = 255;
            n++;
        }
    }
    debug_printf("Verts colored: %d\n", n);
    return RpGeometryUnlock(automap_floor_table.floor->geometry);
}
