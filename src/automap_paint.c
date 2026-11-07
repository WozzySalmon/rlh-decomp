/* automap_paint 0x165440: when the floor has geometry whose vertex colours can be locked, colours every explored vertex blue (0, 0, 200, 255), prints how many, and unlocks. */
#include "automap.h"
#include "system.h"

void automap_paint(void)
{
    AutomapGeometry *geometry = automap_floor->geometry;
    unsigned char (*colours)[4];
    int n;

    if (geometry == 0)
        return;
    colours = geometry->colours;
    if (colours == 0)
        return;
    n = 0;
    if (RpGeometryLock(geometry, 8) == 0)
        return;
    if (automap_floor->vertex_count != 0) {
        int i;

        for (i = 0; i < automap_floor->vertex_count; i++) {
            if ((automap_floor->explored[i >> 5] >> (i & 31)) & 1) {
                colours[i][3] = 255;
                n++;
                colours[i][2] = 200;
                colours[i][0] = 0;
                colours[i][1] = 0;
            }
        }
    }
    debug_printf("Verts colored: %d\n", n);
    RpGeometryUnlock(automap_floor->geometry);
}
