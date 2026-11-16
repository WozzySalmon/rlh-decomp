/* triggers_update_all 0x19eb50: byte for byte the original's (match_check.py: MATCH, 2026-11-12, reads the trigger
 * table gp-relative (the file's own OWN word)).
 * Updates every trigger of the level that is not spent (pulse -1), in table order. */
#include "trigger.h"

/* The original reaches the table gp-relative (lw a1,-27960(gp); verified: the
 * words), so it is this file's own small data. */
OWN(0x410238, TriggerList *trigger_list);

void triggers_update_all(void)
{
    unsigned int i;

    if (!trigger_list)
        return;
    for (i = 0; i < trigger_list->count; i++)
        if (trigger_list->items[i]->pulse != -1)
            trigger_update(trigger_list->items[i]);
}
