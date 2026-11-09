/* screen02_enter 0x16eec8: pauses the sounds, sets the load-menu choice (1
 * before state 11, else 2) and asks the banner panel for its screen (verified). */
#include "screen.h"

void screen02_enter(void)
{
    sound_pause_all(1);
    *(int *)menu_block.bytes = 1;
    menu_block.bytes[4] = 2;
    if (game_state < 11)
        menu_block.bytes[4] = 1;
    screen_request_push(&banner_panel, pause_banner_screen, 0, 1);
}
