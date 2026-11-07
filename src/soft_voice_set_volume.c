/* soft_voice_set_volume 0x15d900: starts a volume ramp to `gain` over `ramp` ticks (marks the volume dirty, flag 0x40); a state-4 voice ramps from its current value, any other jumps from 0. */
#include "sound.h"

void soft_voice_set_volume(SoundVoice *v, int ramp, float gain)
{
    if (v == 0)
        return;
    v->flags |= 0x40;
    v->ramp_left = ramp;
    v->ramp_total = ramp;
    if (v->state != 4) {
        v->ramp_to = gain;
        v->ramp_from = 0.0f;
        v->ramp_value = 0.0f;
    } else {
        v->ramp_to = gain;
        v->ramp_from = v->ramp_value;
    }
}
