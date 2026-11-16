/* ingame_menu_poll 0x172af0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * If the in-game menu was requested, opens it,
 * clears the request and the pressed buttons and returns 1, else 0 (verified). */
#include "screen.h"
#include "state.h"
OWN(0x40fc58, int menu_request);   /* reached gp-relative in the original (own_fix.py) */

int ingame_menu_poll(void)
{
    if (menu_request) {
        ingame_menu_open();
        menu_request = 0;
        pad_pressed = 0;
        return 1;
    }
    return 0;
}
