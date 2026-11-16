/* light_next_phase 0x1276e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/light_next_phase.c)).
 * The light's next animation phase after phase 0
 * (its start phase): 1->2->3->4->1, skipping phases whose length is 0; stops at the start phase. */
#include "light.h"

int light_next_phase(Actor *actor)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    int phase = 0;
    int last;

    last = d->anim;   /* nudge: read once, as the original does */
    while (phase != last) {
        if (phase == 0)
            phase = last;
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
