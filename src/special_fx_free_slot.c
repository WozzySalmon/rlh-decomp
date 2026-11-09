/* special_fx_free_slot 0x1c28c8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Takes the first free slot of the first 64 instance slots, marks it used and returns the address of its data;
 * with all 64 taken it takes slot 64 (verified from the words). The original writes this as one counted loop
 * whose first test the compiler hoisted, with `i = 0` in the branch's delay slot. */
#include "special_fx.h"

SpecialFxEntry *special_fx_free_slot(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (!special_fx_slots[i].used)
            break;
    }
    special_fx_slots[i].used = 1;
    return &special_fx_slots[i].data;
}
