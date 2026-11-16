/* ingame_menu_input_automap_tab 0x16bc40: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * the pressed bits are pad_ports[0].word_108, the pad record's base plus 0x108, not the flat pad_pressed the file
 * used).
 * Pad bit 4 goes to page 5 (journal), bit 8 to page 3 (weapons), bit 0x10
 * closes the menu; then the automap's own input (verified). Reads the same
 * word as pad_pressed through the record, as the original's address
 * computation shows (verified: the words). */
#include "ingame_menu.h"

void ingame_menu_input_automap_tab(MenuView *view)
{
    if (pad_ports[0].word_108 & 0x4) {
        view->page = MENU_PAGE_JOURNAL;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8) {
        view->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
    automap_input();
}
