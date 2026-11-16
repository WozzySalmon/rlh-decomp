/* actor_follow_route_to_point 0x193e48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * attach-position ternary written out at both calls instead of a static helper, and old read once after path_route
 * for both the test and the prev store, stored before the node store).
 * As actor_follow_route_to_actor, but toward a position: the node nearest
 * the actor toward `point`, run to, then the node nearest the point and
 * the next step on the route. Returns 1 while it has a way (verified). */
#include "path.h"

int actor_follow_route_to_point(Actor *actor, RwV3d *point)
{
    PathNode *goal, *next, *old;

    if (!ACTOR_ROUTE_NODE(actor)) {
        ACTOR_ROUTE_NODE(actor) = path_node_run_actions2(
            actor->attach ? actor_target_position(actor->attach) : &actor->pos,
            point, -2, ACTOR_REACH(actor));
        if (!ACTOR_ROUTE_NODE(actor))
            return 0;
    }
    if (!path_step_run(actor, ACTOR_ROUTE_NODE(actor), ACTOR_REACH(actor)))
        return 1;
    goal = path_node_run_actions2(point,
        actor->attach ? actor_target_position(actor->attach) : &actor->pos,
        -2, ACTOR_REACH(actor));
    if (!goal)
        return 0;
    next = path_route(actor, ACTOR_ROUTE_NODE(actor), goal, ACTOR_ROUTE_FLAGS(actor), 1);
    old = ACTOR_ROUTE_NODE(actor);
    if (next == old)
        return 0;
    if (!next)
        return 0;
    ACTOR_ROUTE_PREV(actor) = old;
    ACTOR_ROUTE_NODE(actor) = next;
    return 1;
}
