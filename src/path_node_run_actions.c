/* path_node_run_actions 0x1c7598: UNCHECKED (match_check.py: NO MATCH, 53 words differ, ours 59 words, original
 * 60; the node is passed in t0 where the original copies it to a0 first (one word shorter), so the rest of the
 * function shifts by a word; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the carry-on returns share one return block at the tail, so the store
 * that clears the route node fills the delay slot of the branch next to it, the arm repeats the target test as the
 * original's second beq a2,zero does, and the a0 node copy needs the pin since GCC otherwise reuses t0 and spends
 * one word fewer.
 * Steps an actor along its route toward `target` (0 for none). Arriving at the target clears the route node.
 * Otherwise it finds a route to the target (flag 0x40000000 when there is none, 0x80000000 when there is one), or
 * takes the next node and runs that node's actions (mode 8). Returns 1 when the actor may carry on, 0 when it was
 * just given a node.
 * The `if (!next) goto carry_on` is the one goto left, and it is needed for the match: written as `return 1`, GCC
 * gives each of the three carry-on returns a `li v0,1` of its own and the function comes out a word short.
 * `target` is tested again inside its own arm (the original's second `beq a2,zero` at +0x40, verified in the
 * words). The node copy in a0 for that second test (the original's `daddu a0,t0,zero` at +0x20) needs the pin;
 * without it GCC compares t0 and the function is one word short.
 */
#include "script.h"
#include "path.h"

int path_node_run_actions(Actor *actor, PathNode *target)
{
    PathNode *node;

    if (target) {
        PathNode *copy;   /* the node again, in a0: the original's `daddu a0,t0,zero` (+0x20) */

        node = ACTOR_ROUTE_NODE(actor);
        copy = node;
        if (node == target && (ACTOR_ROUTE_FLAGS(actor) & 0x20000000)) {
            ACTOR_ROUTE_NODE(actor) = 0;
            return 1;
        }
        if (target && copy != target) {   /* the target again, as the original's second test does (+0x40) */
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
            goto carry_on;
        script_run_actions(actor, next->actions, next->action_count, 8, 0);
    }
    ACTOR_ROUTE_FLAGS(actor) |= 0x80000000;
    return 0;
carry_on:
    return 1;
}
