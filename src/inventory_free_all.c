/* inventory_free_all 0x1b3a58: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 50 words, original 50; the loads
 * of the freed pointer and the loop counter decrement are scheduled differently: the original loads it straight into a0
 * and keeps the decrement after the call, ours loads v0, moves it to a0 and hoists the decrement). Frees every actor in the item table (40) and the weapon table (20), clears both
 * tables and the parallel ammo reserve, and resets the three weapon-class slots to -1 (inferred: function-notes;
 * counts and tables verified from the words). The original reaches all of them off item_table's base (they are one
 * block there: item_table[40..59] = weapon_slots, [60..79] = ammo_reserve, [80..82] = weapon_class_slots), so
 * they are indexed from item_table here. */
#include "inventory.h"

void inventory_free_all(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        if (item_table[i])
            actor_free(&item_table[i]->actor);
        item_table[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        if (item_table[40 + i])
            actor_free(&item_table[40 + i]->actor);
        item_table[40 + i] = 0;
        ((int *)item_table)[60 + i] = 0;
    }
    for (i = 2; i >= 0; i--)
        ((int *)item_table)[80 + i] = -1;
}
