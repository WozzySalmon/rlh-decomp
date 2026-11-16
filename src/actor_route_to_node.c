/* actor_route_to_node 0x194000: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two
 * dead-end cases fall to one `return 0`; an early return there adds a word, as the goal store leaves the branch's
 * delay slot).
 * Sets path node `index` (-1 clears) as the
 * actor's goal. In clear line from its model centre at the goal's x/z it
 * runs straight to it; else a start node by its radius, then a route with
 * its flags. Returns 0 when it has no way or is already within its radius
 * of a goal that is its own successor (verified; the port's match-checks). */
#include "path.h"
#include "collision.h"

int actor_route_to_node(Actor *actor, int index)
{
    RwV3d here, goal, centre, probe;
    PathNode *goal_node, *start, *at, *succ;
    RwV3d *pos;

    if (index == -1) {
        ACTOR_ROUTE_GOAL(actor) = 0;
    } else {
        goal_node = path_node_by_index(index);
        ACTOR_ROUTE_GOAL(actor) = goal_node;
        if (goal_node) {
            pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            here.x = pos->x;
            here.y = pos->y;
            here.z = pos->z;
            goal.x = ACTOR_ROUTE_GOAL(actor)->pos.x;
            goal.y = ACTOR_ROUTE_GOAL(actor)->pos.y;
            goal.z = ACTOR_ROUTE_GOAL(actor)->pos.z;
            goal.y = here.y;
            actor_model_center(actor, &centre);
            probe.x = goal.x;
            probe.z = goal.z;
            probe.y = centre.y;
            if (collision_line_clear(&centre, &probe)) {
                ACTOR_ROUTE_NODE(actor) = ACTOR_ROUTE_GOAL(actor);
                return 1;
            }
            start = path_node_run_actions2(&here, &goal, -1, ACTOR_REACH(actor));
            ACTOR_ROUTE_NODE(actor) = start;
            if (!path_route(actor, start, ACTOR_ROUTE_GOAL(actor), ACTOR_ROUTE_FLAGS(actor), 0))
                return 0;
            at = ACTOR_ROUTE_NODE(actor);
            if (at != ACTOR_ROUTE_GOAL(actor))
                return 1;
            succ = path_choose_successor(0, at, at, ACTOR_ROUTE_FLAGS(actor), 0.0f);
            if (succ != ACTOR_ROUTE_NODE(actor))
                return 1;
            goal.x = succ->pos.x;
            goal.y = succ->pos.y;
            goal.z = succ->pos.z;
            goal.y = here.y;
            if (ACTOR_REACH(actor) < vec3_distance(&here, &goal))
                return 1;
        }
    }
    return 0;
}
