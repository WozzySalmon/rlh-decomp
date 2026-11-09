/* inv_combine_accept 0x177490: UNCHECKED (match_check.py: NO MATCH, 42 words differ, ours 73 words, original 63;
 * inv_combine_accept's prototype in inventory_menu.h is void but the original returns 1 when it tried to combine and 0
 * otherwise (v0 is set in delay slots and cleared before the return), so a void definition cannot match; with an int
 * return only the 49 / slt difference of inventory_combine_attempt is left (checked in a scratch copy: 2 differing
 * instructions)). The combine page's Yes: with two parts chosen, finds the first part (item if its kind is 0x1c, else
 * weapon) and the second item; for two items checks inventory_recipe_matches (and sets the view's choice to 0), for a
 * weapon checks inventory_combines_with, then runs inventory_combine_attempt; a failed check sets combine_merge_failed
 * and plays a voice line (verified from the disassembly). */
#include "inventory_menu.h"
#include "rand.h"
#include "sound.h"

OWN(0x40ff30, int combine_merge_failed);

void inv_combine_accept(void)
{
    int is_weapon = 0;
    Weapon *first;
    Weapon *second;

    if (inventory_menu.part_count < 2)
        return;
    if (inventory_menu.part_kind[0] == 0x1c)
        first = inventory_item_at(inventory_menu.part_index[0]);
    else {
        is_weapon = 1;
        first = inventory_weapon_by_order(inventory_menu.part_index[0]);
    }
    second = inventory_item_at(inventory_menu.part_index[1]);
    if (!is_weapon) {
        if (inventory_recipe_matches(second, first)) {
            MENU_VIEW()->choice = 0;
            inventory_combine_attempt();
            return;
        }
    } else if (inventory_combines_with(second, first)) {
        inventory_combine_attempt();
        return;
    }
    combine_merge_failed = 1;
    voice_over_play(rand_int_range(0, 100) > 49 ? 1182 : 1181, 0, 0);
}
