/* soft_voice_volume_ramp_step 0x15dd98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * ramp_left update goes before the ramp_value expression, which lets the scheduler interleave the tick load and
 * store with the float chain (and flips the two products' f0/f1)).
 * One tick of the voice's volume ramp: ramp_value = from * t + to * (1 - t), t = ticks left / total; when none are
 * left it lands on `to`, clears the dirty flag (0x40) and turns a mute (0x200) into a stop request (0x20). */
#include "sound.h"

void soft_voice_volume_ramp_step(SoundVoice *v)
{
    float t;
    unsigned short left;

    if (v == 0)
        return;
    left = v->ramp_left;
    if (v->ramp_left <= 0) {
        v->flags &= ~0x40;
        if (v->flags & 0x200)
            v->flags = (v->flags | 0x20) & ~0x200;
        t = 0.0f;
    } else {
        t = (float)v->ramp_left / (float)v->ramp_total;
    }
    v->ramp_left = left - sound_system.tick;
    v->ramp_value = v->ramp_from * t + v->ramp_to * (1.0f - t);
}
