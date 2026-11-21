/* automap_paint 0x165440: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 71 words, original 71; the
 * loop head's table address and signed-division -1 are swapped, and the back edge reloads the -1).
 * Naming the i / 32 index puts the
 * shifted bit word in v0 as the original has it. It returns RpGeometryUnlock's result (automap.h: void *), which
 * gives the original's jal and jr ra at the end (inferred; its callers don't read it).
 * When the floor has geometry whose vertex colours can be locked, colours every explored vertex blue (0, 0, 200,
 * 255), prints how many, and unlocks, returning the unlock's result (inferred from the call's form). */
#include "automap.h"
#include "system.h"

void *automap_paint(void)
{
    AutomapGeometry *geometry = automap_floor_table.floor->geometry;
    unsigned char (*colours)[4];
    int n, i;
    int bit;
    int idx;   /* the i / 32 index, named so the shifted bit word takes v0 (inferred from the instructions) */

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
        idx = i / 32;
        bit = (int)automap_floor_table.floor->explored[idx] >> i;
        if (bit & 1) {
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
