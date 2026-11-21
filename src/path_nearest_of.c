/* path_nearest_of 0x1cb8b8: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 268 words, original 268;
 * the walk's four loop-start words (its two VU0 block addresses, the link pointer and the count) come in another
 * order. 2026-11-21: the three VU0 distances written out where they are used, maths.h's VU0_DISTANCE_T8 on one
 * aligned float[8] among the locals, in place of two inline helpers over separate u_long128 blocks (125 -> 4);
 * 2026-11-20: was a forced match, its three register pins and empty asm dropped by the owner's rule of
 * 2026-11-19).
 * depth-first search outward along the node links from `from` for the nearest of
 * `candidates` (by summed straight link lengths, `limit` being the length walked so far); a neighbour counts only
 * when its script actions (script_run_actions, mask 4) allow. The best node and distance live in globals; with
 * `first` they restart. Returns the nearest candidate node found so far (0 none); *index gets its index, *distance
 * the best distance. */
#include "path.h"
#include "maths.h"
#include "script.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it; the original reaches it gp-relative */
OWN(0x4112bc, float path_nearest_distance);   /* the original reaches it gp-relative */
OWN(0x4112c0, PathNode *path_nearest_node);

static __inline__ int candidate_index(PathNode **candidates, int count, PathNode *node)
{
    int i;

    for (i = 0; i < count; i++)
        if (node == candidates[i])
            break;
    return i;
}

int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit)
{
    RwV3d a, b;
    float t[8] __attribute__((aligned(16)));
    int found, k, link;
    PathNode *n;
    char *actions;

    if (first) {
        path_nearest_node = 0;
        path_nearest_distance = path_distance_far[1];   /* 0x4105a8: the second element of that array (1e38f) */
    }
    if (path_nearest_distance < limit)
        return 0;
    from->flags |= 1;
    found = candidate_index(candidates, count, from);
    k = 0;
    for (;;) {
        if (found != count)
            break;
    first_link:
        link = from->links[k];
        if ((unsigned short)link == 0xffff)
            goto first_next;
        n = path_nodes->nodes[link];
        found = candidate_index(candidates, count, n);
        if (found < count) {
            int blocked = 0;

            script_run_actions(actor, n->actions, n->action_count, 4, &blocked);
            if (blocked)
                found = count;
            break;
        }
    first_next:
        k++;
        if (k >= 8)
            break;
        if (found != count)
            break;
        goto first_link;
    }
    if (found < count) {
        PathNode *best = candidates[found];

        *index = found;
        path_nearest_node = best;
        a.x = from->pos.x; a.y = from->pos.y; a.z = from->pos.z;
        b.x = best->pos.x; b.y = best->pos.y; b.z = best->pos.z;
        {
            float dd;

            VU0_DISTANCE_T8(dd, t, a, b);
            path_nearest_distance = limit + dd;
        }
    } else {
        short *p;
        int walk_link;

        p = from->links;
        for (k = 7; k >= 0; k--, p++) {
            walk_link = *(short *)p;
            if ((unsigned short)walk_link == 0xffff)
                continue;
            n = path_nodes->nodes[walk_link];
            { int fl; fl = n->flags; if (fl & 1) continue; }
            if (n->group != from->group)
                continue;
            actions = n->actions;
            if (actions && n->action_count > 0) {
                int blocked = 0;

                script_run_actions(actor, actions, n->action_count, 4, &blocked);
                if (blocked)
                    continue;
            }
            {
                float ax;
                float ay;
                float az;

                ax = from->pos.x; ay = from->pos.y; az = from->pos.z;
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
                {
                    float dd;

                    VU0_DISTANCE_T8(dd, t, a, b);   /* the original computes the leg and drops it (inferred from its words) */
                }
                a.x = ax; a.y = ay; a.z = az;
                b.x = n->pos.x; b.y = n->pos.y; b.z = n->pos.z;
            }
            {
                float dd;

                VU0_DISTANCE_T8(dd, t, a, b);
                path_nearest_of(actor, n, count, candidates, index, 0, 0, limit + dd);
            }
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = path_nearest_distance;
    return (int)path_nearest_node;
}
