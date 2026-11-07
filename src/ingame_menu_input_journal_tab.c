/* ingame_menu_input_journal_tab 0x16bcc8: pad bit 4 goes to page 3, bit 8 to
 * page 0, bit 0x4000 to page 4 (goals), bit 0x10 closes the menu (verified). */
#include "ingame_menu.h"

void ingame_menu_input_journal_tab(MenuView *view)
{
    if (pad_pressed & 0x4) {
        view->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x8) {
        view->page = MENU_PAGE_MAP;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x4000) {
        view->page = MENU_PAGE_GOALS;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
}
