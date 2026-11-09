/* inventory_clear 0x1b39c0: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 37 words, original 37; the same
 * three loops, but the original reaches the weapon table, its ammo reserve and the class slots off the item table's
 * base (lui, addiu base, addiu offset; one pointer with -80 and 0 offsets in the second loop) and ours gives each
 * array its own base; counter registers differ too).
 * Empties the item table (40 slots), the weapon table and its parallel ammo reserve (20 each) and sets the three
 * weapon-class slots to -1, without freeing any actor (inferred: function-notes; the counts and tables are
 * verified from the words). */
#include "inventory.h"

void inventory_clear(void)
{
    int i;

    for (i = 39; i >= 0; i--)
        item_table[i] = 0;
    for (i = 19; i >= 0; i--) {
        weapon_slots[19 - i] = 0;
        ammo_reserve[19 - i] = 0;
    }
    for (i = 2; i >= 0; i--)
        weapon_class_slots[i] = -1;
}
