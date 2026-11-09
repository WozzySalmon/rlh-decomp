/* special_fx_slot_release 0x1c2ba0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the instance slot whose data address is the argument; does nothing for 0 or an address that is not a slot's (verified from the words). */
#include "special_fx.h"

void special_fx_slot_release(SpecialFxEntry *data)
{
    int i;

    if (data) {
        char *base = (char *)special_fx_slots;
        char *p = base + 4;

        for (i = 0; i < 128; i++) {
            if ((char *)data == p) {
                *(int *)(p - 4) = 0;
                return;
            }
            p += sizeof(SpecialFxSlot);
        }
    }
}
