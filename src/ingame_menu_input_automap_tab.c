/* ingame_menu_input_automap_tab 0x16bc40: pad bit 4 goes to page 5 (journal),
 * bit 8 to page 3 (weapons), bit 0x10 closes the menu; then the automap's
 * own input (verified). */
#include "ingame_menu.h"

void ingame_menu_input_automap_tab(MenuView *view)
{
    if (pad_pressed & 0x4) {
        view->page = MENU_PAGE_JOURNAL;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x8) {
        view->page = MENU_PAGE_WEAPONS;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x10) {
        ingame_menu_close();
        ui_sound_play(0x15a);
    }
    automap_input();
}
