/* inventory_list_rows 0x175ea0: NO MATCH (match_check.py, 2026-11-19; see the commit for the count). Fills `list`,
 * seven entries of the item or weapon list for the current menu page: entry 3 is the centre (the cursor), 2..0 the
 * entries before it counting up, 4..6 after it counting down; an index past the end wraps only when four or more can
 * be shown, and on the combine page the part already chosen is skipped; empty slots are -1 (verified from the
 * disassembly; roles inferred from the port's notes). On any other page the original computes the count, the last
 * index and the "few" flag from whatever its registers held (verified: its default path); so does this file.
 *
 * What the original's shape needed (each verified by match_check): the page as a switch (its compare tree), the
 * default case computing from the leftovers; the combine-page skip inline (the original calls automap_show for the
 * page each time); the weapon class slots read as item_table entries 80.. (as other files read the weapon slots as
 * entries 40..; the original's address is item_table + k * 4 with 320 in the load). Still different (open): the
 * register choice of the cases (ours computes the weapons case's last and few flag into other registers and copies
 * them), the order of the weapon slot address sum, and the last loop's end test (the original compares a pointer). */
#include "inventory_menu.h"
#include "actor_kind.h"

/* Combine page: step over the entry that is the first chosen part (an item). */
static __inline__ void combine_skip(int *entry, int step)
{
    if (MENU_VIEW()->page == MENU_PAGE_COMBINE
        && inventory_menu.part_kind[0] == KIND_MERGE_ITEM
        && *entry == inventory_menu.part_index[0])
        *entry += step;
}

void inventory_list_rows(int *list)
{
    int count, last, small, shown;
    int pass, i, k;

    switch (MENU_VIEW()->page) {
    case MENU_PAGE_ITEMS:
        count = inventory_count();
        last = count - 1;
        list[3] = inventory_menu.item_index;
        small = count < 4;
        break;
    case MENU_PAGE_COMBINE:
        count = inventory_count();
        last = count - 1;
        list[3] = inventory_menu.item_index;
        shown = last;
        if (inventory_menu.part_kind[0] != KIND_MERGE_ITEM)
            shown = count;
        small = shown < 4;
        break;
    case MENU_PAGE_WEAPONS:
        count = inventory_weapon_count();
        if (count > 0) {
            k = 0;
            while (inventory_menu.weapon_index < 0)
                inventory_set_weapon_cursor((int)item_table[80 + k++]);
        }
        last = count - 1;
        small = count < 4;
        list[3] = inventory_menu.weapon_index;
        break;
    default:
        small = shown < 4;
        last = count - 1;
        break;
    }
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            for (i = 2; i >= 0; i--) {
                list[i] = list[i + 1] + 1;
                combine_skip(&list[i], 1);
                if (!(list[i] < count) && !small)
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
        if (!(list[i] < count))
            list[i] = -1;
        else if (list[i] < 0)
            list[i] = -1;
        else if (count == 0)
            list[i] = -1;
    }
}
