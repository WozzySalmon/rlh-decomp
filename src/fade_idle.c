/* fade_idle 0x1d1768: 1 when no fade time is left and the screen is not held black. */
#include "screenfx.h"

int fade_idle(void)
{
    if (fade_time_left == 0.0f)
        return fade_out == 0;
    return 0;
}
