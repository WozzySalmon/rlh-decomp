/* actor_find_by_route 0x197ce8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since its three
 * VU0 distances are written out where they are used, the second on copies of its points in a frame slot).
 * Among the actors of `kind` (and of `type`, unless it is negative; at most 16 are taken) the one nearest to
 * `actor` along the path graph, or 0. Each candidate is represented by its nearest path node
 * (actor_nearest_path_node_toward); the search runs from the actor's own node (path_nearest_of_wrapper, which
 * leaves the route length in *distance). With a `distance` pointer it ends as the route length plus the straight
 * legs from the actor to its node and from the candidate's node to the candidate. The original first compares the
 * start node with candidate_nodes[count] (one past the last candidate: a stale entry, in effect a bug); when equal
 * it stores the straight actor-to-candidate distance instead (verified from the disassembly; kept as is). */
#include "path.h"

/* The VU0 distances are maths.h's VU0_DISTANCE_T8, written out where they are used. The first and the last are on
 * `t` with the two points as they are; the one from the found actor to its node copies both points into the two
 * halves of `t` first (T_POINT) and takes the distance on `u` (verified: the original's slots at sp+32 and
 * sp+64). */
#define T_POINT(n) ((RwV3d *)(t + 4 * (n)))

Actor *actor_find_by_route(Actor *actor, int kind, int type, float *distance)
{
    PathNode *start;
    Actor *candidate;
    int count;
    int index;
    RwV3d mine, theirs;
    float t[8] __attribute__((aligned(16)));
    float u[8] __attribute__((aligned(16)));

    start = actor_nearest_path_node_toward(actor, actor);
    if (!start)
        return 0;
    count = 0;
    for (candidate = kind_lists[kind].first; candidate; candidate = candidate->next_of_kind) {
        if (type >= 0 && candidate->type != type)
            continue;
        route_candidate_nodes[count] = actor_nearest_path_node_toward(candidate, actor);
        route_candidate_actors[count] = candidate;
        count++;
    }
    index = path_nearest_of_wrapper(actor, start, count, route_candidate_nodes, distance);
    if (index >= count)
        return 0;
    if (distance) {
        if (start != route_candidate_nodes[count]) {
            float to_node, from_node;
            Actor *found;
            RwV3d *p, *q;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            mine.x = p->x; mine.y = p->y; mine.z = p->z;
            theirs.x = start->pos.x; theirs.y = start->pos.y; theirs.z = start->pos.z;
            VU0_DISTANCE_T8(to_node, t, mine, theirs);
            found = route_candidate_actors[index];
            {
                PathNode *node;

                q = found->attach ? actor_target_position(found->attach) : &found->pos;
                T_POINT(0)->x = q->x; T_POINT(0)->y = q->y; T_POINT(0)->z = q->z;
                node = route_candidate_nodes[index];
                T_POINT(1)->x = node->pos.x; T_POINT(1)->y = node->pos.y; T_POINT(1)->z = node->pos.z;
                VU0_DISTANCE_T8(from_node, u, *T_POINT(0), *T_POINT(1));
                *distance = *distance + (to_node + from_node);
            }
        } else {
            Actor *found;
            RwV3d *p, *q;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            mine.x = p->x; mine.y = p->y; mine.z = p->z;
            found = route_candidate_actors[index];
            q = found->attach ? actor_target_position(found->attach) : &found->pos;
            theirs.x = q->x; theirs.y = q->y; theirs.z = q->z;
            VU0_DISTANCE_T8(*distance, t, mine, theirs);
        }
    }
    return route_candidate_actors[index];
}
