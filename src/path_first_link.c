/* path_first_link 0x1cb6f8: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 33 words, original 33; the
 * node pointer and the counter swap t0 and t1; 2026-11-20: was a forced match, its two register pins dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the excluded test jumps to a skip block placed before
 * the loop's next label, so reorg moves its store into the beql delay slot.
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
    int i;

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
        int g;
        g = last->group;
        if (g != group)
            goto next;
    }
    if (last == excluded)
        goto skip;
done:
    return last ? last : skipped;
}
