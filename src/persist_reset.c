/* persist_reset 0x1cc768: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * when a load mode is set (a fresh start or a load): marks the six persistence slots empty (state -1, size 0),
 * frees the inventory, clears the armour slot flags and resets the kind lists, then drops load mode 1 (the fresh
 * start) back to 0 (verified from the words and the port's citations). */
#include "save.h"
#include "inventory.h"
#include "actor_create.h"

OWN(0x4105b4, int save_load_mode);   /* save.h names it */

void persist_reset(void)
{
    PersistSlot *slot;
    int end;

    if (save_load_mode) {
        slot = persist_slots;
        end = (int)slot + 6 * sizeof(PersistSlot);
        do {
            slot->state = -1;
            slot->size = 0;
            slot++;
        } while ((int)slot < end);
        inventory_free_all();
        persist_clear_slot_flags();
        persist_slots_clear();
        if (save_load_mode == 1)
            save_load_mode = 0;
    }
}
