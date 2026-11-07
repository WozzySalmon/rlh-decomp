/* item_use_on_world 0x19eec0: asks every trigger of type 0x50 that is inside and waits for this item's type to fire (sets its request); returns 1 if any did. */
#include "actor.h"
#include "trigger.h"

int item_use_on_world(Actor *item)
{
    unsigned int i;
    int found = 0, type = item->type;

    if (!trigger_list)
        return 0;
    for (i = 0; i < trigger_list->count; i++) {
        Trigger *trigger = trigger_list->items[i];

        if (trigger->type == 0x50 && trigger->inside && trigger->item == type) {
            trigger->fire_request = type;
            found = 1;
        }
    }
    return found;
}
