/* screen09_cb6 0x16a428: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets up the in-game menu view: clears its combine choice (+0x44 = -1), initialises its models and
 * text, sets the page (+0x40) to 3 (weapons), loads the automap, then jumps to screen12_cb4 (verified from the words; the port's
 * notes for the last). */
#include "ingame_menu.h"

void screen09_cb6(void)
{
    MENU_VIEW()->choice = -1;
    ingame_menu_models_init(MENU_VIEW());
    ingame_menu_nothing(MENU_VIEW());
    ingame_menu_text_init(MENU_VIEW());
    MENU_VIEW()->page = 3;
    automap_load();
    screen12_cb4();
}
