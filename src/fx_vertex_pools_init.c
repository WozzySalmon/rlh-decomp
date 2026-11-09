/* fx_vertex_pools_init 0x18a4e8: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 40 words, original 40; the last polygon's link store: the original adds the constant 0x1c51c to the pool address (ori 0xc51c, addu, sw 0(v1)), ours splits it (ori 0x8000, sw 17692(v1)); and the node pool's lui is scheduled one slot apart).
 * Chains the 1000 polygon records and the 100 tree nodes into their free lists (each record's next field points at the following one, the last at none), and zeroes the two in-use counts (verified from the words; the counts are floats: the chained assignment is what gives the original's mtc1 + swc1 pair). The loops use a link pointer and a next pointer (verified: the original steps two pointers). */
#include "bsp.h"

void fx_vertex_pools_init(void)
{
    BspPolygon *next;
    BspPolygon **link;
    BspNode *next_node;
    BspNode **node_link;
    int i;

    bsp_free_polygons = &bsp_polygon_pool[0];
    link = &bsp_polygon_pool[0].next;
    next = &bsp_polygon_pool[1];
    for (i = 998; i >= 0; i--) {
        *link = next;
        link = (BspPolygon **)((char *)link + sizeof(BspPolygon));
        next++;
    }
    bsp_polygon_pool[999].next = 0;
    bsp_free_nodes = &bsp_node_pool[0];
    node_link = &bsp_node_pool[0].next;
    next_node = &bsp_node_pool[1];
    for (i = 98; i >= 0; i--) {
        *node_link = next_node;
        node_link = (BspNode **)((char *)node_link + sizeof(BspNode));
        next_node++;
    }
    bsp_node_pool[99].next = 0;
    bsp_node_count = bsp_polygon_count = 0.0f;
}
