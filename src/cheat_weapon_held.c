/* cheat_weapon_held 0x1acfc0: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 7 words, original 7; the original keeps the table base in v1 and the scaled index summed into it, ours sums into a0 and uses v0).
 * Nonzero when the weapon slot of the given type index is filled (verified from the words: the word at 0x2b8a00 + 4 * index + 160, compared with zero;
 * that is weapon_slots[index], which sits 40 words after item_table; the original reaches it from item_table's base, inferred). 10 runs. */
#include "inventory.h"

int cheat_weapon_held(int index)
{
    Weapon **slot = item_table + index;

    return slot[INVENTORY_ITEM_SLOTS] != 0;
}
