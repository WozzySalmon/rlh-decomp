/* bsp_polygon_free 0x186cf0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C).
 * Puts a polygon record at the head of the free list and counts it out (the count is kept
 * as a float). The original stores the record's next link before the new head, and stores the count last, in the
 * jump's delay slot (the assembler makes that one gp-relative; verified from the words). The link is written
 * through a pointer to it: as a field store GCC takes it to be unable to touch the global and stores the head
 * first; through a plain pointer it keeps the original's order (verified by the match; the memory barrier asm
 * this needed before is gone). */
#include "bsp.h"

void bsp_polygon_free(BspPolygon *polygon)
{
    BspPolygon **link = &polygon->next;

    *link = bsp_free_polygons;
    bsp_free_polygons = polygon;
    bsp_polygon_count = bsp_polygon_count - 1.0f;
}
