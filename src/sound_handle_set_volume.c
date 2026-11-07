/* sound_handle_set_volume 0x160710: sets the handle's voice volume from a decibel step (clamped -40..6) via the gain table, unless the voice has flag 0x200; ramp must be nonzero. */
#include "sound.h"

int sound_handle_set_volume(int handle, int db, int ramp)
{
    SoundVoice *v;
    float gain;

    if (!(sound_system.flags & 1))
        return -4;
    if (ramp == 0)
        return -2;
    if (db < -40)
        db = -40;
    else if (db > 6)
        db = 6;
    gain = sound_gain(db, 0);
    v = sound_voice_of_handle(handle);
    if (v == 0)
        return -3;
    if (v->flags & 0x200)
        return -2;
    soft_voice_set_volume(v, ramp, gain);
    return 0;
}
