/* trigger_actor_edge 0x19e748: for a trigger that tests every nearby character, runs its actions (mask 1 entering, 2 leaving) with that actor as owner when the actor moved and its test now differs from the test at its previous body position (+0xe0). */
#include "actor.h"
#include "trigger.h"
#include "path.h"

RwV3d *actor_target_position(void *attach);

void trigger_actor_edge(Trigger *trigger, Actor *actor)
{
    RwV3d *at = &actor->pos;
    RwV3d *previous = &actor->last_pos;
    int now, before;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    if (at->x == previous->x && at->y == previous->y && at->z == previous->z)
        return;
    now = trigger_test(trigger, actor, 0);
    before = trigger_test(trigger, actor, previous);
    if (now != before)
        script_run_actions(actor, trigger->actions, trigger->action_count,
                           now ? 1 : 2, 0);
}
