/* inventory_clear 0x1b39c0: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 37 words, original 37; the
 * third loop's address: the original adds the class slots' whole offset (328) to item_table's base in one `addiu`
 * after the `lui`/`addiu` pair, ours adds 320 there and the loop index's 8 separately).
 * Empties the item table (40 slots), the weapon table and its parallel ammo reserve (20 each) and sets the three
 * weapon-class slots to -1, without freeing any actor (inferred: function-notes; the counts and tables are
 * verified from the words). The original reaches the weapon tables as offsets from the item table's base (one
 * object: words 40-59 weapon_slots, 60-79 ammo_reserve, 80-82 weapon_class_slots; verified: one `lui` per loop
 * and the offsets 156, 240, 328), so they are written that way here. */
#include "inventory.h"

void inventory_clear(void)
{
    int i;

    for (i = 39; i >= 0; i--)
        item_table[i] = 0;
    for (i = 0; i < 20; i++) {
        item_table[40 + i] = 0;
        ((int *)item_table)[60 + i] = 0;
    }
    for (i = 0; i < 3; i++)
        ((int *)item_table)[80 + i] = -1;
}
