/* player_stick_magnitude 0x138d38: the stick's length capped at 1.0, 0
 * while running is disabled. */
#include "player.h"

float player_stick_magnitude(void)
{
    float x, y, r;

    if (player_run_disabled)
        return 0.0f;
    x = pad_right_stick[0];
    y = pad_right_stick[1];
    r = vu0_sqrt(y * y + x * x);
    if (1.0f < r)
        return 1.0f;
    return r;
}
