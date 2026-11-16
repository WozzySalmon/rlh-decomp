/* path_node_by_index 0x1cb6e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own
 * gp-relative globals declared OWN (own_fix.py)).
 * The level's path node number `index`
 * (0-based; no range check; verified). */
#include "path.h"
OWN(0x410594, PathNodeTable *path_nodes);   /* reached gp-relative in the original (own_fix.py) */

PathNode *path_node_by_index(int index)
{
    return path_nodes->nodes[index];
}
