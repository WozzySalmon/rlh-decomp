/* water_corner_points 0x1e50f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies three path node positions (verified: disassembly): the node numbered node_index to *a, its first link to *b, and that link's first link that is not the node to *c. */
#include "water.h"
#include "path.h"

void water_corner_points(int node_index, RwV3d *a, RwV3d *b, RwV3d *c)
{
    PathNode *node = path_node_by_index(node_index);
    PathNode *link = path_first_link(node, 0);
    PathNode *far_link = path_first_link(link, node);

    a->x = node->pos.x;
    a->y = node->pos.y;
    a->z = node->pos.z;
    b->x = link->pos.x;
    b->y = link->pos.y;
    b->z = link->pos.z;
    c->x = far_link->pos.x;
    c->y = far_link->pos.y;
    c->z = far_link->pos.z;
}
