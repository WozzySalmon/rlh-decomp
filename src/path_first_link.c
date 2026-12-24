/* path_first_link 0x1cb6f8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is a plain
 * loop over the eight links).
 * The first neighbour of `node` in its own group that is not `excluded`. When none qualifies it returns the last
 * neighbour it looked at (any group, even `excluded`), 0 if the node has no links (verified, including the
 * fallback). */
#include "path.h"

OWN(0x410594, PathNodeTable *path_nodes);

PathNode *path_first_link(PathNode *node, PathNode *excluded)
{
    PathNode *found = 0;
    PathNode *skipped = 0;
    int group = node->group;
    int i;

    for (i = 0; i < 8; i++) {
        int link = node->links[i];

        if ((link & 0xffff) == 0xffff)
            continue;
        found = path_nodes->nodes[link];
        if (found->group != group)
            continue;
        if (found != excluded)
            break;
        skipped = found;
    }
    return found ? found : skipped;
}
