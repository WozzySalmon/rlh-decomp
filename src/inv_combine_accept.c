/* inv_combine_accept 0x177490: byte for byte the original's (match_check.py: MATCH, 2026-11-09, since it returns
 * int: the original returns 1 when it tried to combine and 0 otherwise, v0 set in the two success delay slots and
 * cleared before the common epilogue; a void return made the last call a tail call; pass 2, batch 049).
 * The combine page's Yes: with two parts chosen, finds the first part (item if its kind is 0x1c, else weapon) and
 * the second item; for two items checks inventory_recipe_matches (and sets the view's choice to 0), for a weapon
 * checks inventory_combines_with, then runs inventory_combine_attempt; a failed check sets combine_merge_failed
 * and plays a voice line, 1181 below a random 0..99 under 50 else 1182 (all verified from the disassembly). The
 * one caller, inv_combine_input, ignores the result.
 * Both failed checks `goto fail`, which stays for the match: as a one-pass `do { } while (0)` whose `break`
 * reaches the same fail block, the words are the original's but for the two registers holding the weapon flag and
 * the menu base. 8 words differ. */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "rand.h"
#include "sound.h"

OWN(0x40ff30, int combine_merge_failed);

int inv_combine_accept(void)
{
    int is_weapon = 0;
    Weapon *first;
    Weapon *second;

    if (inventory_menu.part_count < 2)
        return 0;
    if (inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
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
    return 1;
fail:
    combine_merge_failed = 1;
    voice_over_play(rand_int_range(0, 100) < 50 ? 1181 : 1182, 0, 0);
    return 0;
}
