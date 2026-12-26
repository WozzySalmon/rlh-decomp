/* heading_step_down 0x13d408: Moves a heading (degrees) down toward a target at up to `rate` degrees, slower the
 * nearer it is; inside a tenth of the rate it snaps to the target; wraps at 360.
 * Written this way to match: rate is scaled in place (rate *= ...) instead of a fresh product. */
#include "player.h"

float heading_step_down(float from, float to, float rate)
{
    float d = from - to;
    float dead = rate * 0.1f;

    if (d < dead || 360.0f - dead < d)
        return to;
    /* the original scales `rate` in place (mul.s into the parameter's own register) */
    if (d > 180.0f) {
        rate *= ((360.0f - from) + to) / 180.0f;
        return fmodf(from + rate, 360.0f);
    }
    rate *= d / 180.0f;
    return from - rate;
}
