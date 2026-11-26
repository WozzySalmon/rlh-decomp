/* inventory_list_rows 0x175ea0: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * Fills `list`, seven entries of the item or weapon list for the current menu page: entry 3 is the centre (the
 * cursor), 2..0 the entries before it counting up, 4..6 after it counting down; an index past the end wraps only
 * when four or more can be shown, and on the combine page the part already chosen is skipped; empty slots are -1
 * (verified from the disassembly; roles inferred from the port's notes). The switch has no default case, as the
 * original's: on any other page count and shown are never set and the original reads leftover registers (the
 * menu never draws this list on another page: inferred). The combine-page skip is an inline helper, so each use
 * calls automap_show again, as the original does. */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "weapon.h"
#include "inventory.h"

/* Combine page: step over the entry that is the first chosen part (an item). */
static __inline__ void combine_skip(int *entry, int step)
{
    if (MENU_VIEW()->page != MENU_PAGE_COMBINE)
        return;
    if (inventory_menu.part_kind[0] != KIND_MERGE_ITEM)
        return;
    if (*entry == inventory_menu.part_index[0])
        *entry += step;
}

void inventory_list_rows(int *list)
{
    int count, last, small, shown;
    int i, k;

    switch (MENU_VIEW()->page) {
    case MENU_PAGE_COMBINE:
        count = inventory_count();
        list[3] = inventory_menu.item_index;
        if (inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
            shown = count - 1;
        else
            shown = count;
        break;
    case MENU_PAGE_ITEMS:
        count = inventory_count();
        shown = count;
        list[3] = inventory_menu.item_index;
        break;
    case MENU_PAGE_WEAPONS:
        count = inventory_weapon_count();
        shown = count;
        if (count > 0) {
            k = 0;
            while (inventory_menu.weapon_index < 0) {
                inventory_set_weapon_cursor(((struct ItemAndWeaponTables *)item_table)->class_slots[k]);
                k++;
            }
        }
        list[3] = inventory_menu.weapon_index;
        break;
    }
    small = shown < 4;
    last = count - 1;
    /* nudge: reuse k as the outer pass counter so it keeps s0 across the switch and passes */
    for (k = 0; k < 2; k++) {
        if (k == 0) {
            for (i = 2; i >= 0; i--) {
                list[i] = list[i + 1] + 1;
                combine_skip(&list[i], 1);
                if (list[i] >= count && !small)
                    list[i] = 0;
                combine_skip(&list[i], 1);
            }
        } else {
            for (i = 4; i < 7; i++) {
                list[i] = list[i - 1] - 1;
                combine_skip(&list[i], -1);
                if (list[i] < 0 && !small)
                    list[i] = last;
                combine_skip(&list[i], -1);
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (list[i] >= count || list[i] < 0 || count == 0)
            list[i] = -1;
    }
}
