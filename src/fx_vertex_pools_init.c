/* fx_vertex_pools_init 0x18a4e8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 40 words, original 40;
 * the two are a scheduling tie at the top: the original has the node pool's lui before addiu v0,v1,17920 and addiu
 * a1,zero,998 after it, ours puts the li first; tried the statement and declaration orders in the results file,
 * none moved it).
 * Chains the 1000 polygon records and the 100 tree nodes into their free lists (each record's next field points at the following one, the last at none), and zeroes the two in-use counts (verified from the words; the counts are floats: the chained assignment is what gives the original's mtc1 + swc1 pair). The loops use a link pointer and a next pointer (verified: the original steps two pointers).
 * The last polygon's link is written through a pointer built from the pool's address held in a local (verified: that is what makes GCC build the whole +0x1c51c offset in a register -- lui 0x1, ori 0xc51c, addu -- as the original does, instead of splitting it into a register part and a store offset); the records' links are at +0x70 and the nodes' at +0x18. */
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
    {
        BspPolygon *pool = bsp_polygon_pool;
        BspPolygon **end = &pool[999].next;

        *end = 0;
    }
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
