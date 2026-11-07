/* light_phase_intensity 0x1277a0: the light's intensity part-way through its current phase
 * (the phase is the data word +0x38): 2 full; 1 rising over `seconds`; 3 falling; else 0. */
#include "light.h"

float light_phase_intensity(Actor *actor, float seconds)
{
    LightData *d = (LightData *)((char *)actor + 0x168);

    if (d->anim == 2)
        return d->intensity;
    if (d->anim == 1) {
        if (seconds == 0.0f)
            return d->intensity;
        return d->intensity * d->phase_time / seconds;
    }
    if (d->anim == 3) {
        if (seconds == 0.0f)
            return 0.0f;
        return d->intensity * (seconds - d->phase_time) / seconds;
    }
    return 0.0f;
}
