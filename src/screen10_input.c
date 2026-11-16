/* screen10_input 0x178278: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the page
 * dispatch is a switch with its cases in value order, both carousel slides ease into one next and store it in each
 * arm, and one count variable serves both list counts).
 * The inventory screen's input: keeps the item and
 * weapon cursors inside their lists, eases both carousel slides toward 0 by
 * 0.1 an update, then runs the page's input (combine, items or weapons)
 * (verified). */
#include "inventory_menu.h"

void screen10_input(void)
{
    int count;
    int limit;
    float slide;
    float next;
    int page;

    count = inventory_count();
    if (count == 0)
        inventory_menu.item_scroll = 0;
    else if (!(inventory_menu.item_index < count))
        inventory_menu.item_index = count - 1;

    count = inventory_weapon_count();
    if (count == 0) {
        inventory_menu.weapon_scroll = 0;
    } else {
        limit = inventory_menu.weapon_index - 2;
        if (!(-1 < limit))
            limit = 0;
        if (count < limit)
            inventory_menu.weapon_scroll = count - 1;
    }

    slide = inventory_menu.item_slide;
    if (slide < 0.0f) {
        next = slide + 0.1f;
        if (!(next < 0.0f))
            next = 0.0f;
        inventory_menu.item_slide = next;
    } else if (0.0f < slide) {
        next = slide - 0.1f;
        if (!(0.0f < next))
            next = 0.0f;
        inventory_menu.item_slide = next;
    }
    slide = inventory_menu.weapon_slide;
    if (slide < 0.0f) {
        next = slide + 0.1f;
        if (!(next < 0.0f))
            next = 0.0f;
        inventory_menu.weapon_slide = next;
    } else if (0.0f < slide) {
        next = slide - 0.1f;
        if (!(0.0f < next))
            next = 0.0f;
        inventory_menu.weapon_slide = next;
    }

    page = MENU_VIEW()->page;
    switch (page) {
    case MENU_PAGE_COMBINE:
        inv_combine_input();
        break;
    case MENU_PAGE_ITEMS:
        inv_items_input();
        break;
    case MENU_PAGE_WEAPONS:
        inv_weapons_input();
        break;
    }
}
