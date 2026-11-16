/* sound_handle_start 0x160428: sets the start flag (0x10) on the handle's voice; -3 for an invalid handle (after a
 * no-op soft_voice_release(0)), -4 if sound is off. */
#include "sound.h"

int sound_handle_start(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0) {
        soft_voice_release(0);
        return -3;
    }
    v->flags |= 0x10;
    return 0;
}
