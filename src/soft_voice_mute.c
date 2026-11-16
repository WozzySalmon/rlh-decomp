/* soft_voice_mute 0x15d950: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Flags the voice muted (0x200) and ramps its volume to 0 over `ramp` ticks (the caller's a1, passed through;
 * verified). */
#include "sound.h"

void soft_voice_mute(SoundVoice *v, int ramp)
{
    if (v == 0)
        return;
    v->flags |= 0x200;
    soft_voice_set_volume(v, 0.0f, ramp);
}
