/* screen_fade 0x1d1708: Starts a fade of |duration| seconds: positive fades to black, zero or negative from black.
 * Written this way to match: fade_out is the file's own gp-relative word (OWN) and the two stores are written
 * time-left first. */
#include "screenfx.h"

OWN(0x410640, int fade_out);

void screen_fade(float duration)
{
    if (duration <= 0.0f) {
        duration = -duration;
        fade_out = 0;
    } else {
        fade_out = 1;
    }
    fade_time_left = duration;
    fade_total = duration;
}
