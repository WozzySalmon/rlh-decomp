/* trigger_use 0x19e998: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the 0x88 branch passes
 * reply, its own 5th argument, on as actions_mention_line's 6th (in t1) through the same cast nodes_mention_line
 * uses, the header's prototype having five, and 0x4d's destination test is written 'dest_state != -1' so its else
 * arm is the out-of-line place_in_region).
 * A message to a trigger. Message 0x2c (use): when it is live and inside, and the user's type is the one it wants,
 * fires it (type 0x4f: only when the user faces it within 90 degrees; 0x4d without a destination state: teleports
 * the user into its region). Message 0x88: asks its actions (mention line, the answer going to `reply`). */
#include "actor.h"
#include "cone.h"
#include "trigger.h"
#include "screen.h"
#include "path.h"
#include "save.h"


void trigger_use(Trigger *trigger, Actor *sender, int message, int data, void *reply)
{
    if (message == 0x2c) {
        if (trigger->pulse == -1)
            return;
        if (trigger->inside == 0)
            return;
        if (trigger->actor_type != 0 && trigger->actor_type != sender->type)
            return;
        if (trigger->type == 0x4d) {
            if (trigger->dest_state != -1) {
                trigger_fire(trigger, sender);
                level_request(trigger->dest_state);
                if (trigger->fresh_start)
                    save_set_load_mode(1);
            } else {
                actor_place_in_region(sender, trigger->region, trigger->teleport_height);
            }
        } else if (trigger->type == 0x4e) {
            trigger_fire(trigger, sender);
        } else if (trigger->type == 0x4f) {
            if (actor_point_in_facing_cone(90.0f, sender, (RwV3d *)trigger, 0))
                trigger_fire(trigger, sender);
        }
    } else if (message == 0x88) {
        ((void (*)(void *, int, Actor *, int, int, void *))actions_mention_line)(trigger->actions, trigger->action_count, sender, 0x88, data, reply);
    }
}
