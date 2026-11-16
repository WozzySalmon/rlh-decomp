/* fx_vertex_pools_init 0x18a4e8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, an if whose
 * second arm never runs, found by the permuter, gives the original's first instructions).
 * Chains the 1000 polygon records and the 100 tree nodes into their free lists (each record's next field points at the following one, the last at none), and zeroes the two in-use counts (verified from the words; the counts are floats: the chained assignment gives the original's mtc1 + swc1 pair, its order the store order). The loops use a link pointer and a next pointer (verified: the original steps two pointers).
 * The last polygon's link is written through a pointer built from the pool's address held in a local (verified: that is what makes GCC build the whole +0x1c51c offset in a register -- lui 0x1, ori 0xc51c, addu -- as the original does, instead of splitting it into a register part and a store offset); the records' links are at +0x70 and the nodes' at +0x18. */
#include "bsp.h"

void fx_vertex_pools_init(void)
{
    BspNode *nodes;
    BspPolygon *next;
    BspPolygon **link;
    BspNode *next_node;
    BspNode **node_link;
    int i;

    bsp_free_polygons = &bsp_polygon_pool[0];
    link = &bsp_polygon_pool[0].next;
    next = &bsp_polygon_pool[1];
    nodes = &bsp_node_pool[0];
    for (i = 998; i >= 0; i--) {
        *link = next;
        link = (BspPolygon **)((char *)link + sizeof(BspPolygon));
        next++;
    }
    {
        BspPolygon *pool = bsp_polygon_pool;
        BspPolygon **end = &pool[999].next;

        *end = 0;
    }
    /* nudge: i is -1 here, so the first arm always runs; the second, never taken, reads the node pool's address
     * taken before the loop, and that alone gives the original's order of the first instructions (found by the
     * permuter, 2026-11-16) */
    if (i != 0) {
        bsp_free_nodes = &bsp_node_pool[0];
        node_link = &bsp_node_pool[0].next;
        next_node = &bsp_node_pool[1];
    } else {
        bsp_free_nodes = nodes;
        node_link = &bsp_node_pool[0].next;
        next_node = &bsp_node_pool[1];
    }
    for (i = 98; i >= 0; i--) {
        *node_link = next_node;
        node_link = (BspNode **)((char *)node_link + sizeof(BspNode));
        next_node++;
    }
    bsp_node_pool[99].next = 0;
    bsp_polygon_count = bsp_node_count = 0.0f;
}
