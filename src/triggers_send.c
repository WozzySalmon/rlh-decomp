/* triggers_send 0x19ebd0: sends a message to every trigger of the level. */
#include "actor.h"
#include "trigger.h"

int triggers_send(Actor *sender, int message, int data, void *reply);

int triggers_send(Actor *sender, int message, int data, void *reply)
{
    unsigned int i;

    if (!trigger_list)
        return 0;
    for (i = 0; i < trigger_list->count; i++)
        trigger_use(trigger_list->items[i], sender, message, data, reply);
    return 0;
}
