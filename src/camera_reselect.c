/* camera_reselect 0x19ec70: for the first trigger that is inside, has a message actor and watches the controlled actor, and is still passing its test, sends that message again to its actor (so a new camera sees it). */
#include "actor.h"
#include "trigger.h"
#include "gameplay.h"

int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);

void camera_reselect(void)
{
    unsigned int i;

    if (!trigger_list)
        return;
    for (i = 0; i < trigger_list->count; i++) {
        Trigger *trigger = trigger_list->items[i];
        Actor *target;

        if (!trigger->inside || trigger->message_actor == -1)
            continue;
        if (actor_by_decl_index(trigger->actor) != controlled_actor)
            continue;
        if (!trigger_test(trigger, actor_by_decl_index(trigger->actor), 0))
            continue;
        target = actor_by_decl_index(trigger->message_actor);
        if (!target)
            return;
        actor_send_message(target, 0, trigger->message, (int)trigger->message_data, 0);
        return;
    }
}
