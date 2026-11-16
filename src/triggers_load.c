/* triggers_load 0x19ead0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * sets up the level's trigger table from the loaded block (verified from the words; roles
 * inferred). With no block (offset 0) the active table is cleared. Otherwise the table is at `offset` from `base`;
 * it is made the active table (trigger_list, a gp-relative word of this file) and each of its pointers is moved by `base`
 * and initialised with trigger_init. */
#include "trigger.h"

OWN(0x410238, TriggerList *trigger_list);

void triggers_load(int offset, int count, void *base)
{
    unsigned int i;

    if (!offset) {
        trigger_list = 0;
        return;
    }
    trigger_list = (TriggerList *)(offset + (int)base);
    for (i = 0; i < trigger_list->count; i++) {
        trigger_list->items[i] = (Trigger *)((int)trigger_list->items[i] + (int)base);
        trigger_init(trigger_list->items[i]);
    }
}
