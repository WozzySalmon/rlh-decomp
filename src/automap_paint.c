/* automap_paint 0x165440: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 71 words, original 71; the
 * shifted word is in v1 and the loop's -1 and +31 in v0 where the original has them the other way round; it
 * returns RpGeometryUnlock's result (automap.h: void *), which gives the original's jal and jr ra at the end
 * (inferred; its callers don't read it); 2026-11-20: was a forced match, its register pin and empty asm dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the floor is read through automap_floor_table at each
 * use, i / 32 divides signed, and the shifted word is held in v0.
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
    return RpGeometryUnlock(automap_floor_table.floor->geometry);
}
