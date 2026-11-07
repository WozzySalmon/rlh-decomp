/* sound_handle_stop 0x1604c8: sets the stop flag (0x20) on the handle's voice; -3 for an invalid handle, -4 if sound is off. */
#include "sound.h"

int sound_handle_stop(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0)
        return -3;
    v->flags |= 0x20;
    return 0;
}
