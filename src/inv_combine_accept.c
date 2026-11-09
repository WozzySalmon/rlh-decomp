/* inv_combine_accept 0x177490: UNCHECKED (match_check.py: NO MATCH, 30 words differ, ours 69 words, original 63;
 * the 6 extra words are one duplicated epilogue: with the record's own void return the call to
 * inventory_combine_attempt is in tail position and GCC makes it a tail call, where the original jumps back to a
 * single epilogue. inv_combine_accept's prototype in inventory_menu.h is void, but the original returns 1 when it
 * tried to combine and 0 otherwise (v0 is set in the two success delay slots and cleared before the common
 * epilogue), so the void definition cannot match: with int inv_combine_accept(void) this same body, with `return 1;`
 * and `return 0;`, is byte for byte the original's (match_check.py: MATCH, 63 words, 12 addresses right, checked in a
 * scratch header copy, 2026-11-09). The combine page's Yes: with two parts chosen, finds the first part (item if its
 * kind is 0x1c, else weapon) and the second item; for two items checks inventory_recipe_matches (and sets the view's
 * choice to 0), for a weapon checks inventory_combines_with, then runs inventory_combine_attempt; a failed check sets
 * combine_merge_failed and plays a voice line, 1181 below a random 0..99 under 50 else 1182 (all verified from the
 * disassembly). */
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
        if (!inventory_recipe_matches(second, first))
            goto fail;
        MENU_VIEW()->choice = 0;
    } else if (!inventory_combines_with(second, first))
        goto fail;
    inventory_combine_attempt();
    return;
fail:
    combine_merge_failed = 1;
    voice_over_play(rand_int_range(0, 100) < 50 ? 1181 : 1182, 0, 0);
}
