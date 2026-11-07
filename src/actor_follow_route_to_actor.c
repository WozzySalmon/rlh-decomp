/* actor_follow_route_to_actor 0x193da0: moves a creature along the path
 * graph toward `target`: picks its current node, runs to it, then routes
 * from there to the node nearest the target. Returns 1 while it has a way,
 * 0 when it has none or the next step is the same node (verified). */
#include "path.h"

int actor_follow_route_to_actor(Actor *actor, Actor *target)
{
    PathNode *goal, *next;

    if (!ACTOR_ROUTE_NODE(actor)) {
        ACTOR_ROUTE_NODE(actor) = actor_nearest_path_node_toward(actor, target);
        if (!ACTOR_ROUTE_NODE(actor))
            return 0;
    }
    if (!path_step_run(actor, ACTOR_ROUTE_NODE(actor), ACTOR_REACH(actor)))
        return 1;
    goal = actor_nearest_path_node_toward(target, actor);
    if (!goal)
        return 0;
    next = path_route(actor, ACTOR_ROUTE_NODE(actor), goal, ACTOR_ROUTE_FLAGS(actor), 1);
    if (next == ACTOR_ROUTE_NODE(actor))
        return 0;
    if (!next)
        return 0;
    {
        PathNode *old = ACTOR_ROUTE_NODE(actor);   /* the node it leaves, read before the store */
        ACTOR_ROUTE_NODE(actor) = next;
        ACTOR_ROUTE_PREV(actor) = old;
    }
    return 1;
}
