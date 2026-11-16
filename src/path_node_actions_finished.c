/* path_node_actions_finished 0x1c7688: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Runs a path node's action list for an actor (mode 1 arriving, 2 leaving); returns 1 when the node has no
 * actions, 0 when the run's result is non-zero, or else whether the actor's route node is still that node. */
#include "script.h"
#include "path.h"

int path_node_actions_finished(Actor *actor, PathNode *node, int mode)
{
    int result = 1;

    if (node && node->actions && node->action_count > 0) {
        if (script_run_actions(actor, node->actions, node->action_count, mode, 0))
            result = 0;
        else
            result = ACTOR_ROUTE_NODE(actor) == node;
    }
    return result;
}
