/* trigger_use 0x19e998: a message to a trigger. Message 0x2c (use): when it is live and inside, and the user's type is the one it wants, fires it (type 0x4f: only when the user faces it within 90 degrees; 0x4d without a destination state: teleports the user into its region). Message 0x88: asks its actions (mention line). */
#include "actor.h"
#include "trigger.h"
#include "screen.h"
#include "path.h"

void actor_place_in_region(Actor *actor, int region, float height) AT(0x193478);   /* args inferred */
int actor_point_in_facing_cone(Actor *actor, RwV3d *point, int a2, float cone);
void actions_mention_line(void *actions, int count, Actor *sender, int message, int data) AT(0x1cbe18);   /* args inferred */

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
            if (trigger->dest_state == -1) {
                actor_place_in_region(sender, trigger->region, trigger->teleport_height);
                return;
            }
            trigger_fire(trigger, sender);
            level_request(trigger->dest_state);
            if (trigger->fresh_start)
                save_set_load_mode(1);
        } else if (trigger->type == 0x4e) {
            trigger_fire(trigger, sender);
        } else if (trigger->type == 0x4f) {
            if (actor_point_in_facing_cone(sender, (RwV3d *)trigger, 0, 90.0f))
                trigger_fire(trigger, sender);
        }
    } else if (message == 0x88) {
        actions_mention_line(trigger->actions, trigger->action_count, sender, 0x88, data);
    }
}
