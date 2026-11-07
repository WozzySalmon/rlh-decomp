/* actor_find_by_route 0x197ce8: among the actors of `kind` (and of `type`, unless it is negative; at most 16 are taken) the one nearest to `actor` along the path graph, or 0. Each candidate is represented by its nearest path node (actor_nearest_path_node_toward); the search runs from the actor's own node (path_nearest_of_wrapper, which leaves the route length in *distance). With a `distance` pointer it ends as the route length plus the straight legs from the actor to its node and from the candidate's node to the candidate. The original first compares the start node with candidate_nodes[count] (one past the last candidate: a stale entry, in effect a bug); when equal it stores the straight actor-to-candidate distance instead (verified from the disassembly; kept as is). */
#include "path.h"

Actor *actor_find_by_route(Actor *actor, int kind, int type, float *distance)
{
    PathNode *start;
    Actor *candidate;
    int count = 0;
    int index;
    RwV3d *mine, *theirs;

    start = actor_nearest_path_node_toward(actor, actor);
    if (!start)
        return 0;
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

            mine = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            to_node = vu0_distance(mine, &start->pos);
            candidate = route_candidate_actors[index];
            theirs = candidate->attach ? actor_target_position(candidate->attach) : &candidate->pos;
            from_node = vu0_distance(theirs, &route_candidate_nodes[index]->pos);
            *distance = *distance + (to_node + from_node);
        } else {
            mine = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            candidate = route_candidate_actors[index];
            theirs = candidate->attach ? actor_target_position(candidate->attach) : &candidate->pos;
            *distance = vu0_distance(mine, theirs);
        }
    }
    return route_candidate_actors[index];
}
