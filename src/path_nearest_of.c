/* path_nearest_of 0x1cb8b8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its distances go
 * through the shared helper that copies both points, and the links are walked by an index).
 * Depth-first search outward along the node links from `from` for the nearest of `candidates` (by summed straight
 * link lengths, `limit` being the length walked so far); a neighbour counts only when its script actions
 * (script_run_actions, mask 4) allow. The best node and distance live in globals; with `first` they restart. Returns
 * the nearest candidate node found so far (0 none); *index gets its index, *distance the best distance. */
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

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit)
{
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
        path_nearest_distance = limit + point_distance(&from->pos, &best->pos);
    } else {
        int walk_link;

        for (k = 0; k < 8; k++) {
            walk_link = from->links[k];
            if ((unsigned short)walk_link == 0xffff)
                continue;
            n = path_nodes->nodes[walk_link];
            if (n->flags & 1)
                continue;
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
                float leg = point_distance(&from->pos, &n->pos);   /* the original computes the leg and drops it (inferred from its words) */

                path_nearest_of(actor, n, count, candidates, index, 0, 0, limit + point_distance(&from->pos, &n->pos));
            }
        }
    }
    from->flags &= 0xfffe;
    if (distance)
        *distance = path_nearest_distance;
    return (int)path_nearest_node;
}
