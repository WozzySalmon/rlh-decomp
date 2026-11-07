/* sound_handle_state 0x160a60: the state of the handle's voice, or -1 when the handle is not valid. */
#include "sound.h"

int sound_handle_state(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0)
        return -1;
    return v->state;
}
