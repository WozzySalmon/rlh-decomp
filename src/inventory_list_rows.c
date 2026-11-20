/* inventory_list_rows 0x175ea0: fills `list`, seven entries of the item or
 * weapon list for the current menu page: entry 3 is the centre (the cursor),
 * 2..0 the entries before it counting up, 4..6 after it counting down;
 * an index past the end wraps only when four or more can be shown, and on
 * the combine page the part already chosen is skipped; empty slots are -1
 * (verified from the disassembly; roles inferred from the port's notes).
 * On any other page the original sets nothing and reads leftover registers;
 * here count, last and small are 0 there (a default case, so GCC sees them
 * set; the menu never draws this list on another page: inferred).
 * The page is a switch (the original's compare tree: 2, then < 3, 1, 3); the
 * combine-page skip is a macro, so each use calls automap_show again, as the
 * original does; the weapon cursor search is a goto loop (the original's loop
 * is not strength-reduced: it indexes the class slots from item_table's base,
 * inventory.h's ItemAndWeaponTables, each time). Not yet the original's words:
 * the registers of count, last, small and list, the default path's delay
 * slots, and the skip's last test (bne where the original has bnel; open). */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "weapon.h"
#include "inventory.h"

/* Combine page: step over the entry that is the first chosen part (an item). */
#define COMBINE_SKIP(entry, step)                                              \
    do {                                                                       \
        if (MENU_VIEW()->page == MENU_PAGE_COMBINE                             \
            && inventory_menu.part_kind[0] == KIND_MERGE_ITEM                  \
            && (entry) == inventory_menu.part_index[0])                        \
            (entry) += (step);                                                 \
    } while (0)

void inventory_list_rows(int *list)
{
    int count, last, small, shown;
    int pass, i, k;

    switch (MENU_VIEW()->page) {
    case MENU_PAGE_COMBINE:
        count = inventory_count();
        list[3] = inventory_menu.item_index;
        last = count - 1;
        shown = last;
        if (inventory_menu.part_kind[0] != KIND_MERGE_ITEM)
            shown = count;
        small = shown < 4;
        break;
    case MENU_PAGE_ITEMS:
        count = inventory_count();
        last = count - 1;
        small = count < 4;
        list[3] = inventory_menu.item_index;
        break;
    case MENU_PAGE_WEAPONS:
        count = inventory_weapon_count();
        if (count > 0) {
            k = 0;
            if (inventory_menu.weapon_index < 0) {
            again:
                inventory_set_weapon_cursor(((struct ItemAndWeaponTables *)item_table)->class_slots[k++]);
                if (inventory_menu.weapon_index < 0)
                    goto again;
            }
        }
        last = count - 1;
        small = count < 4;
        list[3] = inventory_menu.weapon_index;
        break;
    default:
        count = 0;
        last = 0;
        small = 0;
        break;
    }
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            for (i = 2; i >= 0; i--) {
                list[i] = list[i + 1] + 1;
                COMBINE_SKIP(list[i], 1);
                if (!(list[i] < count) && !small)
                    list[i] = 0;
                COMBINE_SKIP(list[i], 1);
            }
        } else {
            for (i = 4; i < 7; i++) {
                list[i] = list[i - 1] - 1;
                COMBINE_SKIP(list[i], -1);
                if (list[i] < 0 && !small)
                    list[i] = last;
                COMBINE_SKIP(list[i], -1);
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
