/* trigger_actor_edge 0x19e748: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the at pointer is
 * assigned in an if/else (both arms load at->x, the else's addiu going in the test's delay slot), the three-vector
 * equality is a named int (GCC builds it in v1 with the 0 and 1 in the compare branches' delay slots), and the
 * last test returns before the tail call (if (now == before) return; then the call) so script_run_actions is a
 * sibling jump).
 * For a trigger that tests every nearby character, runs its actions (mask 1 entering, 2 leaving) with that actor
 * as owner when the actor moved and its test now differs from the test at its previous body position (+0xe0). */
#include "script.h"
#include "actor.h"
#include "trigger.h"
#include "path.h"


void trigger_actor_edge(Trigger *trigger, Actor *actor)
{
    RwV3d *at;
    RwV3d *previous;
    int now, before, same;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
    previous = &actor->last_pos;
    same = at->x == previous->x && at->y == previous->y && at->z == previous->z;
    if (same)
        return;
    now = trigger_test(trigger, actor, 0);
    before = trigger_test(trigger, actor, previous);
    if (now == before)
        return;
    script_run_actions(actor, trigger->actions, trigger->action_count,
                       now ? 1 : 2, 0);
}
