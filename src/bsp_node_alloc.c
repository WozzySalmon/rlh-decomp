/* bsp_node_alloc 0x186c90: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Takes a tree node off the free list, counts it (a float count), zeroes its 0x1c bytes and returns it; 0 when the list is empty (verified). */
#include "bsp.h"
#include "system.h"

BspNode *bsp_node_alloc(void)
{
    BspNode *node = bsp_free_nodes;

    if (node != 0) {
        bsp_node_count = bsp_node_count + 1.0f;
        bsp_free_nodes = node->next;
        memset(node, 0, 0x1c);
    }
    return node;
}
