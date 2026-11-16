/* screen02_exit 0x16ef28: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Clears the load-menu word and closes the banner panel's screen (verified). */
#include "screen.h"
OWN(0x40fc4c, int pause_banner_screen);   /* reached gp-relative in the original (own_fix.py) */

void screen02_exit(void)
{
    *(int *)menu_block.bytes = 0;
    screen_request_close(&banner_panel, pause_banner_screen);
}
