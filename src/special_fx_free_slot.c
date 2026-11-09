/* special_fx_free_slot 0x1c28c8: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 21 words, original 21; ours schedules the zeroing of the counter before the load of the first slot's flag; the original has it in the branch's delay slot).
 * Takes the first free slot of the first 64 instance slots (the first is tested before the loop), marks it used and returns the address of its data; with all 64 taken it takes slot 64 (verified from the words). */
#include "special_fx.h"

SpecialFxEntry *special_fx_free_slot(void)
{
    int i = 0;

    if (special_fx_slots[0].used) {
        SpecialFxSlot *p = special_fx_slots;

        do {
            i++;
            if (i >= 64)
                break;
            p++;
        } while (p->used);
    }
    special_fx_slots[i].used = 1;
    return &special_fx_slots[i].data;
}
