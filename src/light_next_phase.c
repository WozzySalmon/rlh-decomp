/* light_next_phase 0x1276e0: the light's next animation phase after phase 0
 * (its start phase): 1->2->3->4->1, skipping phases whose length is 0; stops at the start phase. */
#include "light.h"

int light_next_phase(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);
    int phase = 0;

    while (phase != d->anim) {
        if (phase == 0)
            phase = d->anim;
        if (phase == 1)
            phase = 2;
        else if (phase == 2)
            phase = 3;
        else if (phase == 3)
            phase = 4;
        else
            phase = 1;
        if (light_phase_duration(phase, d) != 0.0f)
            break;
    }
    return phase;
}
