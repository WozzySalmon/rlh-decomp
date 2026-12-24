/* light_phase_intensity 0x1277a0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since cases 1 and
 * 3 share one variable).
 * The light's intensity part-way through its current phase (2 full; 1 rising over `seconds`; 3 falling; else 0).
 * It is a switch (verified: the compare tree splits at 3); case 1 falls through to case 2's full intensity, and case 3
 * to the 0, when no time is left in the phase. `level` serves both cases: with a variable in each, GCC joins the ends
 * of cases 1 and 3, which the original keeps apart. */
#include "light.h"

float light_phase_intensity(Actor *actor, float seconds)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    float level;

    switch (d->anim) {
    case 1:
        if (seconds != 0.0f) {
            float full = d->intensity;

            level = d->phase_time;
            return full * level / seconds;
        }
        /* no time left in the phase */
    case 2:
        return d->intensity;
    case 3:
        if (seconds != 0.0f) {
            level = d->intensity * (seconds - d->phase_time);
            return level / seconds;
        }
    default:
        return 0.0f;
    }
}
