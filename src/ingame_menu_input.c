/* ingame_menu_input 0x16bb68: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the switch's
 * journal case is written before the goals case, the layout the original has (its jump-table blocks in that
 * order)).
 * The in-game menu's input: the cheat-code entry
 * first, then the page's own input by the view's page (verified). */
#include "ingame_menu.h"
#include "journal.h"

void ingame_menu_input(MenuView *view)
{
    screen63_input();
    if (menu_cheat == 0)
        menu_cheat = menu_object_reset(game_alloc(0x68));
    if (cheat_input(menu_cheat))
        return;
    ingame_menu_close_on_button();
    switch (view->page) {
    case MENU_PAGE_MAP:
        ingame_menu_input_automap_tab(view);
        break;
    case MENU_PAGE_COMBINE:
    case MENU_PAGE_ITEMS:
    case MENU_PAGE_WEAPONS:
        screen10_input();
        break;
    case MENU_PAGE_JOURNAL:
        journal_state_flag = 0;
        ingame_menu_input_journal_tab(view);
        journal_page_input();
        break;
    case MENU_PAGE_GOALS:
        ingame_menu_input_goals_tab(view);
        journal_page_input();
        break;
    }
}
