/* ingame_menu_close_on_button 0x16fff8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Closes the in-game menu when Start (pad bit 0x100) came down (verified). */
#include "screen.h"

void ingame_menu_close_on_button(void)
{
    if (pad_pressed & 0x100)
        ingame_menu_close();
}
