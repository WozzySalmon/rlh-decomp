/* death_banner_step 0x169be8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * One update of the banner panel: closing, it
 * slides out 5 per update and at BANNER_HIDDEN swaps in the queued screen
 * (or none); otherwise, with a screen showing, it slides in to BANNER_SHOWN;
 * then the display timer counts down and starts the close at 0 (verified). */
#include "screen.h"

void death_banner_step(BannerPanel *panel)
{
    if (panel->closing) {
        panel->position += 5;
        if (panel->position >= BANNER_HIDDEN) {
            if (panel->queued != 0) {
                panel->screen = panel->queued;
                panel->queued = 0;
            } else {
                panel->screen = 0;
            }
            panel->closing = 0;
        }
    } else if (panel->position != BANNER_SHOWN) {
        if (panel->screen != 0) {
            panel->position -= 5;
            if (panel->position < BANNER_SHOWN + 1)
                panel->position = BANNER_SHOWN;
        }
    }
    if (panel->timer_active) {
        if (panel->timer != 0) {
            panel->timer--;
            if (panel->timer == 0) {
                panel->timer_active = 0;
                panel->closing = 1;
            }
        }
    }
}
