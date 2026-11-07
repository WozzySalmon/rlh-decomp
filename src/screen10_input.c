/* screen10_input 0x178278: the inventory screen's input: keeps the item and
 * weapon cursors inside their lists, eases both carousel slides toward 0 by
 * 0.1 an update, then runs the page's input (combine, items or weapons)
 * (verified). */
#include "inventory_menu.h"

void screen10_input(void)
{
    int count;
    int weapons;
    int limit;
    float slide;
    int page;

    count = inventory_count();
    if (count == 0)
        inventory_menu.item_scroll = 0;
    else if (!(inventory_menu.item_index < count))
        inventory_menu.item_index = count - 1;

    weapons = inventory_weapon_count();
    if (weapons == 0) {
        inventory_menu.weapon_scroll = 0;
    } else {
        limit = inventory_menu.weapon_index - 2;
        if (!(-1 < limit))
            limit = 0;
        if (weapons < limit)
            inventory_menu.weapon_scroll = weapons - 1;
    }

    slide = inventory_menu.item_slide;
    if (slide < 0.0f) {
        slide = slide + 0.1f;
        inventory_menu.item_slide = (slide < 0.0f) ? slide : 0.0f;
    } else if (0.0f < slide) {
        slide = slide - 0.1f;
        inventory_menu.item_slide = (0.0f < slide) ? slide : 0.0f;
    }
    slide = inventory_menu.weapon_slide;
    if (slide < 0.0f) {
        slide = slide + 0.1f;
        inventory_menu.weapon_slide = (slide < 0.0f) ? slide : 0.0f;
    } else if (0.0f < slide) {
        slide = slide - 0.1f;
        inventory_menu.weapon_slide = (0.0f < slide) ? slide : 0.0f;
    }

    page = MENU_VIEW()->page;
    if (page == MENU_PAGE_ITEMS)
        inv_items_input();
    else if (page == MENU_PAGE_COMBINE)
        inv_combine_input();
    else if (page == MENU_PAGE_WEAPONS)
        inv_weapons_input();
}
