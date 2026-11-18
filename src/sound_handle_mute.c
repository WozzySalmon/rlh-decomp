/* sound_handle_mute 0x160550: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the voice lookup
 * written out as voice_fx_on has it (v cleared in both arms, the serial in a local) with the voice pool as OWN,
 * which keeps the handle in a0 and the sound-system base in a2).
 * Mutes the handle's voice, ramping its volume to 0 over `ms` (passed on in a1 to
 * soft_voice_mute); -3 for an invalid handle, -4 if sound is off. The prototype's second argument is a ramp length
 * in ticks as soft_voice_set_volume takes it (inferred). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);   /* the voice pool (verified: gp-relative here; the header's name) */

/* sound_voice_of_handle (sound.h) against this file's own copy of the voice array pointer. */
static __inline__ SoundVoice *voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    int serial = (int)((unsigned int)handle >> 16);
    SoundVoice *v;
    SoundVoice *w;

    if (sound_system.voice_count * 176 < index) {
        v = 0;
    } else {
        w = sound_voices + index;
        v = 0;
        if (w != 0 && w->serial == serial)
            v = w->active ? w : 0;
    }
    return v;
}

int sound_handle_mute(int handle, int ms)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = voice_of_handle(handle);
    if (v == 0)
        return -3;
    soft_voice_mute(v, ms);
    return 0;
}
