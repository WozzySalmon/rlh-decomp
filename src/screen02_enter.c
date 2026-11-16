/* screen02_enter 0x16eec8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, pause_banner_screen is
 * this file's own small data (OWN), so the game's assembler reaches it gp-relative as the original does).
 * Pauses the sounds, sets the load-menu choice (1
 * before state 11, else 2) and asks the banner panel for its screen (verified). */
#include "screen.h"

OWN(0x40fc4c, int pause_banner_screen);   /* the original file's own small data: the game's assembler loads it gp-relative */

void screen02_enter(void)
{
    sound_pause_all(1);
    *(int *)menu_block.bytes = 1;
    menu_block.bytes[4] = 2;
    if (game_state < 11)
        menu_block.bytes[4] = 1;
    screen_request_push(&banner_panel, pause_banner_screen, 0, 1);
}
