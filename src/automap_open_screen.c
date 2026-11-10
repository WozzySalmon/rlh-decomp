/* automap_open_screen 0x16bb60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Screen 9's entry opens the automap page;
 * the view argument is passed along but automap_open ignores it (verified). */
#include "ingame_menu.h"

void automap_open_screen(MenuView *view)
{
    automap_open();
}
