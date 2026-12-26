/* fade_idle 0x1d1768: 1 when no fade time is left and the screen is not held black.
 * Written this way to match: its two globals are    the file's own gp-relative data and the test is one &&. */
#include "screenfx.h"

OWN(0x41063c, float fade_time_left);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x410640, int fade_out);

int fade_idle(void)
{
    return fade_time_left == 0.0f && fade_out == 0;
}
