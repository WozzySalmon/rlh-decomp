/* trigger_tick 0x19e590: byte for byte the original's (match_check.py: MATCH, 2026-11-12, changed written as
 * inside != trigger->inside: the xor's temporary gets its own register ($2) instead of being merged into the
 * changed variable ($17)).
 * re-tests a trigger for `actor`, and returns whether it changed state this update (after its delay, its type's
 * rules and the pulse). Also keeps the zone actor. */
#include "actor.h"
#include "trigger.h"
#include "screen.h"
#include "save.h"

int trigger_tick(Trigger *trigger, Actor *actor)
{
    int inside, changed;

    inside = trigger_test(trigger, actor, 0);
    changed = inside != trigger->inside;
    trigger->inside = inside;
    if (0.0f < trigger->delay) {
        if (inside) {
            if (changed)
                trigger->delay_counter = (int)(trigger->delay * 30.0f);
            if (trigger->delay_counter > 0) {
                trigger->delay_counter--;
                changed = trigger->delay_counter == 0;
            }
        } else if (changed) {
            trigger->delay_counter = 0;
        }
    } else if (trigger->type == 0x4d) {
        if (!inside || trigger->actor_type || trigger->dest_state == -1) {
            changed = 0;
        } else {
            trigger_fire(trigger, actor);
            level_request(trigger->dest_state);
            if (trigger->fresh_start)
                save_set_load_mode(1);
            changed = 0;
        }
    } else if (trigger->type == 0x4e || trigger->type == 0x4f) {
        changed = 0;
    } else if (trigger->type == 0x50) {
        int request = trigger->fire_request;

        trigger->fire_request = 0;
        changed = request != 0;
    }
    if (trigger->mode == 1 && trigger->pulse > 0) {
        trigger->inside = 0;
        trigger_fire(trigger, actor);
        changed = 0;
        trigger->pulse = -1;
    }
    if (inside) {
        if (trigger->zone_actor >= 0)
            trigger_zone_actor = actor_by_decl_index(trigger->zone_actor);
    } else if (trigger->zone_actor >= 0) {
        if (trigger_zone_actor == actor_by_decl_index(trigger->zone_actor))
            trigger_zone_actor = 0;
    }
    return changed;
}
