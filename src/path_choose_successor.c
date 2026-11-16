/* path_choose_successor 0x1cb558: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the neighbour
 * index is tested with & 0xffff on the signed short (lh + andi) and the random range's float is a local computed
 * before the kept test).
 * Picks the node to go to after `from`
 * from its neighbours (same group, flags a subset of `flags`, and with
 * `actor` given, its actions run with event mask 4 not blocking). `at` is
 * the node the walker just came from or stands on: it is kept out of the
 * candidates; if it is a neighbour it is returned with probability
 * governed by `chance` (a random 0..count+1 below it), and when no other
 * neighbour exists. Otherwise a random candidate; 0 if none (verified). */
#include "script.h"
#include "path.h"
#include "rand.h"

PathNode *path_choose_successor(Actor *actor, PathNode *from, PathNode *at, unsigned int flags, float chance)
{
    PathNode *candidates[8];
    PathNode *kept = 0;
    int count = 0;
    int group = from->group;
    int i;
    float limit;

    for (i = 0; i < 8; i++) {
        PathNode *node;
        int blocked;

        if ((from->links[i] & 0xffff) == 0xffff)
            continue;
        node = path_nodes->nodes[from->links[i]];
        if ((node->flags & flags) != node->flags)
            continue;
        if (node->group != group)
            continue;
        if (actor && node->actions && node->action_count > 0) {
            blocked = 0;
            script_run_actions(actor, node->actions, node->action_count, 4, &blocked);
            if (blocked)
                continue;
        }
        if (node == at)
            kept = node;
        else
            candidates[count++] = node;
    }
    if (count == 0)
        return kept;
    limit = (float)(count + 1);
    if (kept && rand_float_range(0.0f, limit) < chance)
        return kept;
    return candidates[rand_index(count - 1)];
}
