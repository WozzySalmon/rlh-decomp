/* path_first_link 0x1cb6f8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the excluded
 * test jumps to a skip block placed before the loop's next label, so reorg moves its store into the beql delay
 * slot).
 * The first neighbour of `node` in its own
 * group that is not `excluded`. When none qualifies it returns the last
 * neighbour it looked at (any group, even `excluded`), 0 if the node has
 * no links (verified, including the fallback). */
#include "path.h"

OWN(0x410594, PathNodeTable *path_nodes);

PathNode *path_first_link(PathNode *node, PathNode *excluded)
{
    PathNode *last = 0;
    PathNode *skipped = 0;
    int group = node->group;
    register int i asm("$8"); /* nudge: the original keeps the index in t0 */

    /* The loop is written with labels to keep the original's block order: the
     * first link is tested before the loop and jumps straight to the group test. */
    i = 0;
    if ((node->links[0] & 0xffff) == 0xffff)
        goto next;
    last = path_nodes->nodes[node->links[0]];
    goto check;
skip:
    /* nudge: this block sits before `next`, so reorg copies its store into the
     * excluded test's beql delay slot and drops the block (the original's beql) */
    skipped = last;
next:
    if (++i >= 8)
        goto done;
    if ((node->links[i] & 0xffff) == 0xffff)
        goto next;
    last = path_nodes->nodes[node->links[i]];
check:
    {
        register int g asm("$3"); /* nudge: the original reads the group into v1 */
        g = last->group;
        if (g != group)
            goto next;
    }
    if (last == excluded)
        goto skip;
done:
    return last ? last : skipped;
}
