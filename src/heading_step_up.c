/* heading_step_up 0x13d4b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one return at the end
 * (the d>180 arm's own return became a goto to it), which is what gave the original's separate jr ra in that arm,
 * its one shared epilogue after the d<=180 arm, and the delay slot the d<=180 branch takes from it).
 * The same toward a larger heading: moves up to `rate` degrees, slower the nearer it is; snaps inside a tenth of
 * the rate; wraps below 0 by adding 360. */
#include "player.h"

float heading_step_up(float from, float to, float rate)
{
    float d = to - from;
    float dead = rate * 0.1f;
    float r;

    if (d < dead) {
        r = to;
        goto out;
    }
    if (360.0f - dead < d) {
        r = to;
        goto out;
    }
    if (d > 180.0f) {
        rate = rate * (((360.0f - to) + from) / 180.0f);
        r = from - rate;
        if (r < 0.0f)
            goto wrap;
        goto out;
    } else if (d <= 180.0f) {
        rate = rate * (d / 180.0f);
        r = from + rate;
        goto out;
    }
    goto out;
wrap:
    r = r + 360.0f;
out:
    return r;
}
