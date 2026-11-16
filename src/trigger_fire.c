/* trigger_fire 0x19e168: byte for byte the original's (match_check.py: MATCH, 2026-11-12, case 0 keeps its value
 * in one local that both arms assign (one trigger_set, plain bne)).
 * A trigger changed state: writes its output flag by type and mode, on entering clears its entry flag and sends
 * its message, then runs its actions (mask 1 entering, 2 leaving) with `actor` as owner. */
#include "script.h"
#include "actor.h"
#include "trigger.h"
#include "path.h"
#include "save.h"


void trigger_fire(Trigger *trigger, Actor *actor)
{
    Actor *target;
    int value;

    if (trigger->type == 0x4d) {
        trigger_set(trigger->output, 1);
        save_set_section_flag(trigger->dest_state, trigger->output);
    } else {
        switch (trigger->mode) {
        case 0:
            value = trigger->inside;            /* read before the test, so the load serves both arms (verified: plain bne) */
            if (trigger->type == 0x4f)
                value = trigger_get(trigger->output) == 0;
            trigger_set(trigger->output, value);
            break;
        case 1:
            trigger_set(trigger->output, trigger->inside);
            if (trigger->inside == 0)
                trigger->output = TRIGGER_NEVER;
            trigger->pulse = trigger->inside;
            break;
        case 2:
            trigger_set(trigger->output, 1);
            break;
        }
    }
    if (trigger->inside) {
        trigger_set(trigger->entry_clear, 0);
        if (trigger->inside && trigger->message_actor != -1) {
            target = actor_by_decl_index(trigger->message_actor);
            if (target)
                actor_send_message(target, 0, trigger->message, (int)trigger->message_data, 0);
        }
    }
    script_run_actions(actor, trigger->actions, trigger->action_count,
                       trigger->inside ? 1 : 2, 0);
}
