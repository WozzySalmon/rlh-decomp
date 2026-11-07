/* path_node_by_index 0x1cb6e0: the level's path node number `index`
 * (0-based; no range check; verified). */
#include "path.h"

PathNode *path_node_by_index(int index)
{
    return path_nodes->nodes[index];
}
