/* bsp_node_init 0x186e50: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Allocates a tree node, stores the plane (normal and d), the polygon, clears the polygon's link and the node's two links, returns the node (verified). */
#include "bsp.h"

BspNode *bsp_node_init(BspPolygon *polygon, RwV3d *normal, float d)
{
    BspNode *node = bsp_node_alloc();

    node->plane_normal = *normal;
    polygon->next = 0;
    node->polygon = polygon;
    node->plane_d = d;
    node->front = 0;
    node->next = 0;
    return node;
}
