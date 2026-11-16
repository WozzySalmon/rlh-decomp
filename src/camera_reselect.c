/* camera_reselect 0x19ec70: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since trigger_list is
 * this file's own gp-relative word (OWN) and the watched actor's lookup result is kept in one local for
 * trigger_test).
 * For the first trigger that is inside, has a message actor and watches the controlled actor, and is still passing
 * its test, sends that message again to its actor (so a new camera sees it). */
#include "actor.h"
#include "trigger.h"
#include "gameplay.h"

OWN(0x410238, TriggerList *trigger_list);   /* trigger.h names it; the original reaches it gp-relative, so it is this file's own */

void camera_reselect(void)
{
    unsigned int i;

    if (!trigger_list)
        return;
    for (i = 0; i < trigger_list->count; i++) {
        Trigger *trigger = trigger_list->items[i];
        Actor *actor;
        Actor *target;

        if (!trigger->inside || trigger->message_actor == -1)
            continue;
        actor = actor_by_decl_index(trigger->actor);
        if (actor != controlled_actor)
            continue;
        if (!trigger_test(trigger, actor, 0))
            continue;
        target = actor_by_decl_index(trigger->message_actor);
        if (!target)
            return;
        actor_send_message(target, 0, trigger->message, (int)trigger->message_data, 0);
        return;
    }
}
