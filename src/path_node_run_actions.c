/* path_node_run_actions 0x1c7598: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the three
 * carry-on returns share one tail return block (the goto) so the route end's store fills a delay slot, the arm
 * repeats the target test as the original's second beq a2,zero does, and the a0 node copy needs the pin since GCC
 * otherwise reuses t0 and spends one word fewer).
 * Steps an actor along its route toward `target` (0 for none): arriving clears the route node, otherwise it routes to the target (flag 0x40000000 when there is no route, 0x80000000 when one was found) or takes the next node and runs that node's actions (mode 8); returns 1 when the actor may carry on, 0 when it was just given a node.
 * The three "carry on" returns share one return block at the function's tail (the goto), so the route end's `route_node = 0` lands in its jump's delay slot. `target` is tested again inside its own arm: the original's second `beq a2,zero` at +0x40 (verified in the words). The node copy in a0 for the second test (the original's `daddu a0,t0,zero` at +0x20, one word ours would not spend) needs the pin; without it GCC compares t0 and the function is one word short. */
#include "script.h"
#include "path.h"

int path_node_run_actions(Actor *actor, PathNode *target)
{
    PathNode *node;

    if (target) {
        register PathNode *same asm("$4");

        node = ACTOR_ROUTE_NODE(actor);
        same = node;
        if (node == target && (ACTOR_ROUTE_FLAGS(actor) & 0x20000000)) {
            ACTOR_ROUTE_NODE(actor) = 0;
            goto carry_on;
        }
        if (target && same != target) {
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
        goto carry_on;
    {
        PathNode *previous = ACTOR_ROUTE_PREV(actor);
        PathNode *next;

        ACTOR_ROUTE_PREV(actor) = node;
        next = path_choose_successor(actor, node, previous, ACTOR_ROUTE_FLAGS(actor), 0.0f);
        ACTOR_ROUTE_NODE(actor) = next;
        ACTOR_ROUTE_GOAL(actor) = next;   /* stored even when there is none (a delay-slot store; verified) */
        if (!next)
            goto carry_on;
        script_run_actions(actor, next->actions, next->action_count, 8, 0);
    }
    ACTOR_ROUTE_FLAGS(actor) |= 0x80000000;
    return 0;
carry_on:
    return 1;
}
