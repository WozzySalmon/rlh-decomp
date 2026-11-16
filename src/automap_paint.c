/* automap_paint 0x165440: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the floor is read
 * through automap_floor_table at each use, i / 32 divides signed, and the shifted word is held in v0).
 * When the floor has geometry whose vertex colours can be locked, colours every explored vertex blue (0, 0, 200,
 * 255), prints how many, and unlocks. */
#include "automap.h"
#include "system.h"

void automap_paint(void)
{
    AutomapGeometry *geometry = automap_floor_table.floor->geometry;
    unsigned char (*colours)[4];
    int n, i;
    register int bit asm("$2");   /* nudge: the original keeps the shifted bit word in v0, the rest of the loop in v1 */

    if (geometry == 0)
        return;
    colours = geometry->colours;
    if (colours == 0)
        return;
    n = 0;
    if (RpGeometryLock(geometry, 8) == 0)
        return;
    /* the floor is re-read from the table at each use (verified: a `lw` of +0x1490 before every field
     * read); it is a signed shift of a signed word in the original (srav, not an unsigned srlv) */
    for (i = 0; i < automap_floor_table.floor->vertex_count; i++) {
        bit = (int)automap_floor_table.floor->explored[i / 32] >> i;
        if (bit & 1) {
            colours[i][0] = 0;
            colours[i][1] = 0;
            colours[i][2] = 200;
            colours[i][3] = 255;
            n++;
        }
    }
    debug_printf("Verts colored: %d\n", n);
    RpGeometryUnlock(automap_floor_table.floor->geometry);
    asm volatile("" ::: "memory");   /* nudge: the original's last call is a jal and its own jr ra, not a sibling jump */
}
