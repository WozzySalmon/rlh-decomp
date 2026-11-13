/* bsp_polygon_free 0x186cf0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Puts a polygon record at the head of the free list and counts it out (the count is kept
 * as a float). The original stores the record's next link before the new head, and stores the count last, in the
 * jump's delay slot (the assembler makes that one gp-relative; verified from the words). */
#include "bsp.h"

void bsp_polygon_free(BspPolygon *polygon)
{
    float count = bsp_polygon_count - 1.0f;

    polygon->next = bsp_free_polygons;
    /* nudge: the scheduler puts the head's store first (it has no load to wait for); the original's link store is
     * first, so the two are kept apart. */
    asm volatile("" ::: "memory");
    bsp_free_polygons = polygon;
    bsp_polygon_count = count;
}
