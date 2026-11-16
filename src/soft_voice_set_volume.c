/* soft_voice_set_volume 0x15d900: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * stores are in the original's order and the two zeros are one chained assignment in one float register).
 * Starts a volume ramp to `gain` over `ramp` ticks (marks the volume dirty, flag 0x40); a state-4 voice ramps from its current value, any other jumps from 0.
 * The original stores ramp_total, then the flags, then ramp_left (verified: the disassembly). */
#include "sound.h"

void soft_voice_set_volume(SoundVoice *v, float gain, int ramp)
{
    if (v == 0)
        return;
    v->ramp_total = ramp;
    v->flags |= 0x40;
    v->ramp_left = ramp;
    if (v->state != 4) {
        v->ramp_to = gain;
        v->ramp_from = v->ramp_value = 0.0f;
    } else {
        v->ramp_to = gain;
        v->ramp_from = v->ramp_value;
    }
}
