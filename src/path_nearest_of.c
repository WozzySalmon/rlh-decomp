/* path_nearest_of 0x1cb8b8: depth-first search outward along the node links from `from` for the nearest of
 * `candidates` (by summed straight link lengths, `limit` being the length walked so far); a neighbour counts only
 * when its script actions (script_run_actions, mask 4) allow. The best node and distance live in globals; with
 * `first` they restart. Returns the nearest candidate node found so far (0 none); *index gets its index, *distance
 * the best distance. */
#include "path.h"
#include "script.h"

static int candidate_index(PathNode **candidates, int count, PathNode *node)
{
    int i;

    for (i = 0; i < count; i++)
        if (candidates[i] == node)
            return i;
    return i;
}

int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit)
{
    int found, k;
    PathNode *n;

    if (first) {
        path_nearest_node = 0;
        path_nearest_distance = path_nearest_start_distance;
    }
    if (path_nearest_distance < limit)
        return 0;
    from->flags |= 1;
    found = candidate_index(candidates, count, from);
    if (found == count) {
        for (k = 0; k < 8; k++) {
            if ((unsigned short)from->links[k] == 0xffff)
                continue;
            n = path_nodes->nodes[from->links[k]];
            found = candidate_index(candidates, count, n);
            if (found < count) {
                int blocked = 0;

                script_run_actions(actor, n->actions, n->action_count, 4, &blocked);
                if (blocked)
                    found = count;
                break;
            }
        }
    }
    if (found < count) {
        PathNode *best = candidates[found];

        *index = found;
        path_nearest_node = best;
        path_nearest_distance = limit + vu0_distance(&from->pos, &best->pos);
    } else {
        for (k = 0; k < 8; k++) {
            if ((unsigned short)from->links[k] == 0xffff)
                continue;
            n = path_nodes->nodes[from->links[k]];
            if (n->flags & 1)
                continue;
            if (n->group != from->group)
                continue;
            if (n->action_count > 0) {
                int blocked = 0;

                script_run_actions(actor, n->actions, n->action_count, 4, &blocked);
                if (blocked)
                    continue;
            }
            path_nearest_of(actor, n, count, candidates, index, 0, 0, limit + vu0_distance(&from->pos, &n->pos));
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = path_nearest_distance;
    return (int)path_nearest_node;
}
