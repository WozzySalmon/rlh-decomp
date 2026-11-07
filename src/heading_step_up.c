/* heading_step_up 0x13d4b0: the same toward a larger heading: moves up to `rate` degrees, slower the nearer it is; snaps inside a tenth of the rate; wraps below 0 by adding 360. */
#include "player.h"

float heading_step_up(float from, float to, float rate)
{
    float d = to - from;
    float dead = rate * 0.1f;
    float r;

    if (d < dead || 360.0f - dead < d)
        return to;
    if (d > 180.0f) {
        r = from - rate * (((360.0f - to) + from) / 180.0f);
        if (r < 0.0f)
            r = r + 360.0f;
        return r;
    }
    return from + rate * (d / 180.0f);
}
