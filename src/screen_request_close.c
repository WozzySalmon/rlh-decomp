/* screen_request_close 0x169bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts the banner panel closing if it
 * shows `screen` (verified). */
#include "screen.h"

void screen_request_close(BannerPanel *panel, int screen)
{
    if (panel->screen == screen)
        panel->closing = 1;
}
