/* heading_step_up 0x13d4b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one returned value:
 * every arm sets r and the function returns it once at the end, and the d<=180 test stays an explicit condition.
 * That is what gives the d>180 arm its own jr ra, one shared epilogue after the d<=180 arm, and the delay slot the
 * d<=180 branch takes from it).
 * The same toward a larger heading: moves up to `rate` degrees, slower the nearer it is; snaps inside a tenth of
 * the rate; wraps below 0 by adding 360. */
#include "player.h"

float heading_step_up(float from, float to, float rate)
{
    float d = to - from;
    float dead = rate * 0.1f;
    float r;

    if (d < dead)
        r = to;
    else if (360.0f - dead < d)
        r = to;
    else if (d > 180.0f) {
        rate = rate * (((360.0f - to) + from) / 180.0f);
        r = from - rate;
        if (r < 0.0f)
            r = r + 360.0f;
    } else if (d <= 180.0f) {
        rate = rate * (d / 180.0f);
        r = from + rate;
    }
    return r;
}
