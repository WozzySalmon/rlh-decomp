/* path_find_route 0x1cb1d8: finds the next node to head for on a route
 * from `from` to `to` over the path graph, depth first with `from`'s
 * flag bit 0 marking visited. A neighbour qualifies if unvisited, in
 * `from`'s group, its flags a subset of `flags`, and its actions (event
 * mask 4, run for `owner`) don't block. `to` itself is taken as the
 * answer when it is a direct neighbour whose actions don't block. With
 * want_distance the cheapest route wins (distance summed along it), else
 * the first that reaches `to`. *distance receives the best length (the
 * "far" constant when none). Returns the node to go to next, 0 if no
 * route (verified). */
#include "script.h"
#include "path.h"

PathNode *path_find_route(Actor *owner, PathNode *from, PathNode *to, unsigned int flags, int want_distance, float *distance)
{
    PathNode *result = 0;
    float best = path_distance_far;
    float total = 0.0f;
    int reached = (from == to);
    int i;

    from->flags |= 1;
    if (!reached) {
        for (i = 0; i < 8; i++) {
            PathNode *node;

            if ((unsigned short)from->links[i] == 0xffff)
                continue;
            node = path_nodes->nodes[from->links[i]];
            if (node == to) {
                int blocked = 0;

                script_run_actions(owner, node->actions, node->action_count, 4, &blocked);
                reached = (blocked == 0);
                break;
            }
        }
    }
    if (reached) {
        result = to;
        if (want_distance)
            best = vu0_distance(&from->pos, &to->pos);
    } else {
        for (i = 0; i < 8; i++) {
            PathNode *node;

            if ((unsigned short)from->links[i] == 0xffff)
                continue;
            node = path_nodes->nodes[from->links[i]];
            if (node->flags & 1)
                continue;
            if (node->group != from->group)
                continue;
            if ((node->flags & flags) != node->flags)
                continue;
            if (node->actions && node->action_count > 0) {
                int blocked = 0;

                script_run_actions(owner, node->actions, node->action_count, 4, &blocked);
                if (blocked)
                    continue;
            }
            if (!path_find_route(owner, node, to, flags, want_distance, &total))
                continue;
            if (!want_distance) {
                result = node;
                break;
            }
            total = total + vu0_distance(&from->pos, &node->pos);
            if (total < best) {
                best = total;
                result = node;
            }
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = best;
    return result;
}
