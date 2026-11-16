/* ingame_menu_draw 0x16a4e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since every case
 * ends with return, so the dithering and hud_end are a sibling call in each one, as the original repeats them).
 * Draws the in-game menu: the UI camera, the panel, the tab bar, then the page the view
 * is on (automap 0, combine 1, items 2, weapons 3, goals 4, journal 5); every page but the automap's (which ends the
 * pass itself) turns dithering back on and ends the pass (verified from the disassembly). Each case ends the pass
 * itself: the original repeats the dithering and the end of the pass in every case (it has no shared tail). */
#include "ui_draw.h"
#include "ingame_menu.h"
#include "journal.h"

void ingame_menu_draw(MenuView *view)
{
    ui_camera_begin(0, 0, 0, 1, 1);
    gs_reg_set(1, 0);
    hud_panel_draw(1);
    ingame_menu_tabs_draw(view);
    switch (view->page) {
    case MENU_PAGE_MAP:
        automap_page_draw(view);
        return;
    case MENU_PAGE_COMBINE:
        ingame_menu_combine_tab_draw(view);
        gs_reg_set(1, 1);
        hud_end();
        return;
    case MENU_PAGE_ITEMS:
        ingame_menu_items_tab_draw(view);
        gs_reg_set(1, 1);
        hud_end();
        return;
    case MENU_PAGE_WEAPONS:
        ingame_menu_weapons_tab_draw(view);
        gs_reg_set(1, 1);
        hud_end();
        return;
    case MENU_PAGE_JOURNAL:
        ingame_menu_journal_tab_draw(view);
        journal_page_draw();
        gs_reg_set(1, 1);
        hud_end();
        return;
    case MENU_PAGE_GOALS:
        ingame_menu_goals_tab_draw(view);
        journal_page_draw();
        gs_reg_set(1, 1);
        hud_end();
        return;
    default:
        return;
    }
}
