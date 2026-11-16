/* ingame_menu_input_goals_tab 0x16bd78: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The in-game menu's input on the goals page: pad bit 4 goes to page 3 (weapons), bit 8 to
 * page 0 (map), bit 0x1000 to page 5 (journal), bit 0x10 closes the menu (verified from the words). Reads the pressed bits as
 * pad_ports[0].word_108 (the same word as pad_pressed). */
#include "ingame_menu.h"

void ingame_menu_input_goals_tab(MenuView *view)
{
    if (pad_ports[0].word_108 & 0x4) {
        view->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8) {
        view->page = MENU_PAGE_MAP;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x1000) {
        view->page = MENU_PAGE_JOURNAL;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
}
