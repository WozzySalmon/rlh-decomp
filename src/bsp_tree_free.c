/* bsp_tree_free 0x186d20: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/bsp_tree_free.c)).
 * Frees a polygon tree node: each child subtree in turn (the front link, then the one at
 * +0x18), then the polygons hanging on the node's plane, one by one through bsp_polygon_free, then the node itself:
 * it becomes the free list's head through its +0x18 link (which was its second child link) and the node count, a
 * float, drops by one. The original loads the next child before testing it (beql), tests node->polygon in a0 and
 * keeps the current polygon in s0 across bsp_polygon_free, loading the next one in the call's delay slot, and stores
 * the count last, in the jump's delay slot (verified from the words). */
#include "bsp.h"

void bsp_tree_free(BspNode *node)
{
    BspPolygon *polygon;
    BspPolygon *next;
    float count;
    float one;

    if (node->front != 0)
        bsp_tree_free(node->front);
    if (node->next != 0)
        bsp_tree_free(node->next);
    one = 1.0f;   /* nudge: the 1.0 loaded before the polygon loop, as in the original */
    if (node->polygon != 0) {
        polygon = node->polygon;
        do {
            next = polygon->next;
            bsp_polygon_free(polygon);
            polygon = next;
        } while (polygon != 0);
    }
    count = one;
    count = bsp_node_count - count;
    node->next = bsp_free_nodes;
    /* nudge: the scheduler puts the free list head's store first (it has no load to wait for); the original's
     * link store is first, so the two are kept apart. */
    asm volatile("" ::: "memory");
    bsp_free_nodes = node;
    bsp_node_count = count;
}
