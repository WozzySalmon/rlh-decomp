/* item_use_on_world 0x19eec0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, with the loop
 * inside `if (trigger_list)` both exits branch to the shared return, `int type = item->type` read once after the
 * zero-trip test, and `type == trigger->item` in that operand order; the file declares trigger_list OWN
 * (gp-relative, as the original reaches it)).
 * Asks every trigger of type 0x50 that is inside and waits for this item's type to fire (sets its request);
 * returns 1 if any did. */
#include "actor.h"
#include "trigger.h"

OWN(0x410238, TriggerList *trigger_list);   /* trigger.h names it */

int item_use_on_world(Actor *item)
{
    unsigned int i;
    int found = 0;

    if (trigger_list) {
        int type = item->type;

        for (i = 0; i < trigger_list->count; i++) {
            Trigger *trigger = trigger_list->items[i];

            if (trigger->type == 0x50 && trigger->inside && type == trigger->item) {
                trigger->fire_request = type;
                found = 1;
            }
        }
    }
    return found;
}
