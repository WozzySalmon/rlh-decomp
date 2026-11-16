/* ingame_menu_input_journal_tab 0x16bcc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * reading the pressed word through the pad_ports record (pad_ports[0].word_108) gives the record base and its 264
 * displacement the original has, where the flat pad_pressed symbol loads with %lo in the load).
 * Pad bit 4 goes to page 3, bit 8 to
 * page 0, bit 0x4000 to page 4 (goals), bit 0x10 closes the menu (verified). The pressed bits are pad_ports[0].word_108, the same word as pad_pressed. */
#include "ingame_menu.h"

void ingame_menu_input_journal_tab(MenuView *view)
{
    if (pad_ports[0].word_108 & 0x4) {
        view->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8) {
        view->page = MENU_PAGE_MAP;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        view->page = MENU_PAGE_GOALS;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
}
