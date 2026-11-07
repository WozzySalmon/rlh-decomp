/* screen_fade 0x1d1708: starts a fade of |duration| seconds: positive fades to black, zero or negative from black. */
#include "screenfx.h"

void screen_fade(float duration)
{
    if (duration <= 0.0f) {
        duration = -duration;
        fade_out = 0;
    } else {
        fade_out = 1;
    }
    fade_total = duration;
    fade_time_left = duration;
}
