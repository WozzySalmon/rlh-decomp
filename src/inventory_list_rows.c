/* inventory_list_rows 0x175ea0: fills `list`, seven entries of the item or
 * weapon list for the current menu page: entry 3 is the centre (the cursor),
 * 2..0 the entries before it counting up, 4..6 after it counting down;
 * an index past the end wraps only when four or more can be shown, and on
 * the combine page the part already chosen is skipped; empty slots are -1
 * (verified from the disassembly; roles inferred from the port's notes).
 * On any other page the original uses leftover registers: here they are 0. */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "weapon.h"

/* Combine page: step over the entry that is the first chosen part (an item). */
static int combine_skip(int value, int step)
{
    if (MENU_VIEW()->page == MENU_PAGE_COMBINE) {
        if (inventory_menu.part_kind[0] == KIND_MERGE_ITEM) {
            if (value == inventory_menu.part_index[0])
                value = value + step;
        }
    }
    return value;
}

void inventory_list_rows(int *list)
{
    int page = MENU_VIEW()->page;
    int count = 0, last = 0, small = 0;
    int pass, i, k;

    if (page == MENU_PAGE_ITEMS) {
        count = inventory_count();
        last = count - 1;
        list[3] = inventory_menu.item_index;
        small = count < 4;
    } else if (page == MENU_PAGE_COMBINE) {
        int shown;

        count = inventory_count();
        last = count - 1;
        list[3] = inventory_menu.item_index;
        shown = last;
        if (inventory_menu.part_kind[0] != KIND_MERGE_ITEM)
            shown = count;
        small = shown < 4;
    } else if (page == MENU_PAGE_WEAPONS) {
        count = inventory_weapon_count();
        if (count > 0 && inventory_menu.weapon_index < 0) {
            k = 0;
            do {
                inventory_set_weapon_cursor(weapon_class_slots[k++]);
            } while (inventory_menu.weapon_index < 0);
        }
        last = count - 1;
        small = count < 4;
        list[3] = inventory_menu.weapon_index;
    }
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            for (i = 2; i >= 0; i--) {
                list[i] = list[i + 1] + 1;
                list[i] = combine_skip(list[i], 1);
                if (!(list[i] < count) && !small)
                    list[i] = 0;
                list[i] = combine_skip(list[i], 1);
            }
        } else {
            for (i = 4; i < 7; i++) {
                list[i] = list[i - 1] - 1;
                list[i] = combine_skip(list[i], -1);
                if (list[i] < 0 && !small)
                    list[i] = last;
                list[i] = combine_skip(list[i], -1);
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
