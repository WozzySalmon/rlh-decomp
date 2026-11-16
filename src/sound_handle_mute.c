/* sound_handle_mute 0x160550: mutes the handle's voice, ramping its volume to 0 over `ms` (passed on in a1 to
 * soft_voice_mute); -3 for an invalid handle, -4 if sound is off. The prototype's second argument is a ramp length
 * in ticks as soft_voice_set_volume takes it (inferred). */
#include "sound.h"

int sound_handle_mute(int handle, int ms)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0)
        return -3;
    soft_voice_mute(v, ms);
    return 0;
}
