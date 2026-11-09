/* screen02_exit 0x16ef28: clears the load-menu word and closes the banner panel's screen (verified). */
#include "screen.h"

void screen02_exit(void)
{
    *(int *)menu_block.bytes = 0;
    screen_request_close(&banner_panel, pause_banner_screen);
}
