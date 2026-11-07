/* path_first_link 0x1cb6f8: the first neighbour of `node` in its own
 * group that is not `excluded`. When none qualifies it returns the last
 * neighbour it looked at (any group, even `excluded`), 0 if the node has
 * no links (verified, including the fallback). */
#include "path.h"

PathNode *path_first_link(PathNode *node, PathNode *excluded)
{
    PathNode *last = 0;
    PathNode *skipped = 0;
    int group = node->group;
    int i;

    for (i = 0; i < 8; i++) {
        if ((unsigned short)node->links[i] == 0xffff)
            continue;
        last = path_nodes->nodes[node->links[i]];
        if (last->group != group)
            continue;
        if (last == excluded) {
            skipped = last;
            continue;
        }
        break;
    }
    return last ? last : skipped;
}
