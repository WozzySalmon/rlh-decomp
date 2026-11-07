/* triggers_update_all 0x19eb50: updates every trigger of the level that is not spent (pulse -1), in table order. */
#include "trigger.h"

void triggers_update_all(void)
{
    unsigned int i;

    if (!trigger_list)
        return;
    for (i = 0; i < trigger_list->count; i++)
        if (trigger_list->items[i]->pulse != -1)
            trigger_update(trigger_list->items[i]);
}
