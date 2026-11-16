/* path_follow_step 0x198dd8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the previous node
 * read from the actor at each use and the distance kept in a local, not a cached prev across the calls).
 * One step toward the actor's current route node (walking if `walk`, else running). Past the node's reach the
 * actor's "left the previous node" flag (route flags bit 31) is cleared, running the previous node's leaving
 * actions; on arrival (inferred from the step's result) it runs the node's arriving actions and, if it may carry
 * on, the goal's. Returns 1 when there is no route node, else the goal-node result. */
#include "npc.h"
#include "attach.h"

int path_follow_step(Actor *actor, int walk)
{
    PathNode *node = ACTOR_ROUTE_NODE(actor);
    int arrived, result;

    if (!node)
        return 1;
    if (walk)
        arrived = path_step_walk(actor, &node->pos, node->scale);
    else
        arrived = path_step_run(actor, node, node->scale);
    if ((int)ACTOR_ROUTE_FLAGS(actor) < 0) {
        if (!ACTOR_ROUTE_PREV(actor)) {
            ACTOR_ROUTE_FLAGS(actor) &= 0x7fffffff;
        } else {
            RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            float dist = vec3_distance(pos, &ACTOR_ROUTE_PREV(actor)->pos);

            if (ACTOR_ROUTE_PREV(actor)->scale < dist) {
                ACTOR_ROUTE_FLAGS(actor) &= 0x7fffffff;
                path_node_actions_finished(actor, ACTOR_ROUTE_PREV(actor), 2);
            }
        }
    }
    result = 0;
    if (arrived && path_node_actions_finished(actor, ACTOR_ROUTE_NODE(actor), 1))
        result = path_node_run_actions(actor, ACTOR_ROUTE_GOAL(actor));
    return result;
}
