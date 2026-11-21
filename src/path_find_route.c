/* path_find_route 0x1cb1d8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since both VU0
 * distances are written out where they are used on one aligned float[8] among the locals: the direct one with
 * maths.h's VU0_DISTANCE_T8, the walk's through a pointer to the array set before the loop (its first store through
 * the array, the rest through the pointer, the second block's address made in the loop); 57 words differed before).
 * 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of 2026-11-19.
 * Finds the next node to head for on a route
 * from `from` to `to` over the path graph, depth first with `from`'s
 * flag bit 0 marking visited. A neighbour qualifies if unvisited, in
 * `from`'s group, its flags a subset of `flags`, and its actions (event
 * mask 4, run for `owner`) don't block. `to` itself is taken as the
 * answer when it is a direct neighbour whose actions don't block. With
 * want_distance the cheapest route wins (distance summed along it), else
 * the first that reaches `to`. *distance receives the best length (the
 * "far" constant when none). Returns the node to go to next, 0 if no
 * route (verified). */
#include "maths.h"
#include "script.h"
#include "path.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it; the original reaches it gp-relative */

PathNode *path_find_route(Actor *owner, PathNode *from, PathNode *to, unsigned int flags, int want_distance, float *distance)
{
    PathNode *result = 0;
    float best = path_distance_far[0];
    float total = 0.0f;
    int reached = (from == to);
    PathNode *node;
    RwV3d a, b;
    float t[8] __attribute__((aligned(16)));
    short *p2;
    float *pa;
    int i;

    from->flags |= 1;
    if (!reached) {
        /* Indexed: the original keeps the link count in s3 and lets the compiler make the walk pointer. */
        for (i = 0; i < 8; i++) {
            short link = from->links[i];

            if ((unsigned short)link == 0xffff)
                continue;
            node = path_nodes->nodes[link];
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
        if (want_distance) {
            a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
            b.x = to->pos.x; b.y = to->pos.y; b.z = to->pos.z;
            VU0_DISTANCE_T8(best, t, a, b);
        }
    } else {
        pa = t;
        for (i = 0, p2 = from->links; i < 8; i++, p2++) {
            short link = *p2;

            if ((unsigned short)link == 0xffff)
                continue;
            node = path_nodes->nodes[link];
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
            a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
            b.x = node->pos.x; b.y = node->pos.y; b.z = node->pos.z;
            {
                float dd;

                /* the first store to the slot's sp offset, the rest through pa */
                t[0] = a.x; pa[1] = a.y; pa[2] = a.z;
                pa[4] = b.x; pa[5] = b.y; pa[6] = b.z;
                VU0_DISTANCE_T8_ASM(dd, pa, t + 4);
                total = total + dd;
            }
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
