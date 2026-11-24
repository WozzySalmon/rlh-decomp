/* screen33_enter 0x169ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Entering the main menu: clears the idle clock
 * and the sub-mode, and shows the labels (verified). */
#include "screen.h"
OWN(0x40fc1c, unsigned int menu_idle_start);   /* reached gp-relative in the original (own_fix.py) */

void screen33_enter(void)
{
    menu_idle_start = 0;
    main_menu_state.labels_shown = 1;
    game_sub_mode = 0;
}
