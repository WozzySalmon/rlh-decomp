/* screen_request_push 0x169b78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Asks the banner panel to show `screen`:
 * without `replace` it is refused while one shows; with it the showing one
 * slides out first and `screen` is queued. A nonzero `timer` starts the
 * display countdown. Returns 1 if accepted (verified). */
#include "screen.h"

int screen_request_push(BannerPanel *panel, int screen, unsigned short timer, int replace)
{
    if (!replace) {
        if (panel->screen != 0)
            return 0;
        panel->screen = screen;
        panel->position = BANNER_HIDDEN;
    } else if (panel->screen != 0) {
        panel->queued = screen;
        panel->closing = 1;
    } else {
        panel->screen = screen;
        panel->position = BANNER_HIDDEN;
    }
    if (timer != 0) {
        panel->timer = timer;
        panel->timer_active = 1;
    }
    return 1;
}
