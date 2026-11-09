/* bsp_polygon_alloc 0x186c30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Takes a polygon record off the free list, counts it (a float count), zeroes its 0x74 bytes and returns it; 0 when the list is empty (verified). */
#include "bsp.h"
#include "system.h"

BspPolygon *bsp_polygon_alloc(void)
{
    BspPolygon *polygon = bsp_free_polygons;

    if (polygon != 0) {
        bsp_polygon_count = bsp_polygon_count + 1.0f;
        bsp_free_polygons = polygon->next;
        memset(polygon, 0, 0x74);
    }
    return polygon;
}
