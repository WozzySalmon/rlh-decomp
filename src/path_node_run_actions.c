/* path_node_run_actions 0x1c7598: steps an actor along its route toward `target` (0 for none): arriving clears the route node, otherwise it routes to the target (flag 0x40000000 when there is no route, 0x80000000 when one was found) or takes the next node and runs that node's actions (mode 8); returns 1 when the actor may carry on, 0 when it was just given a node. */
#include "script.h"
#include "path.h"

int path_node_run_actions(Actor *actor, PathNode *target)
{
    PathNode *node;

    if (target) {
        node = ACTOR_ROUTE_NODE(actor);
        if (node == target && (ACTOR_ROUTE_FLAGS(actor) & 0x20000000)) {
            ACTOR_ROUTE_NODE(actor) = 0;
            return 1;
        }
        if (node != target) {
            PathNode *found;

            ACTOR_ROUTE_PREV(actor) = node;
            found = path_route(actor, node, target, ACTOR_ROUTE_FLAGS(actor), 1);
            ACTOR_ROUTE_NODE(actor) = found;
            if (!found) {
                ACTOR_ROUTE_FLAGS(actor) |= 0x40000000;
                return 1;
            }
            ACTOR_ROUTE_FLAGS(actor) |= 0x80000000;
            return 0;
        }
    } else {
        node = ACTOR_ROUTE_NODE(actor);
    }
    if (!node)
        return 1;
    {
        PathNode *previous = ACTOR_ROUTE_PREV(actor);
        PathNode *next;

        ACTOR_ROUTE_PREV(actor) = node;
        next = path_choose_successor(actor, node, previous, ACTOR_ROUTE_FLAGS(actor), 0.0f);
        ACTOR_ROUTE_NODE(actor) = next;
        ACTOR_ROUTE_GOAL(actor) = next;   /* stored even when there is none (a delay-slot store; verified) */
        if (!next)
            return 1;
        script_run_actions(actor, next->actions, next->action_count, 8, 0);
    }
    ACTOR_ROUTE_FLAGS(actor) |= 0x80000000;
    return 0;
}
