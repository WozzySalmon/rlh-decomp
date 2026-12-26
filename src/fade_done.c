/* fade_done 0x1d1740: 1 when no fade time is left. */
#include "screenfx.h"
OWN(0x41063c, float fade_time_left);   /* reached gp-relative in the original (own_fix.py) */

int fade_done(void)
{
    return fade_time_left == 0.0f;
}
