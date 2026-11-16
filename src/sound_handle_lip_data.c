/* sound_handle_lip_data 0x1605e0: marks the handle's voice as wanting lip data (flag 0x80), unless it is in state
 * 6. */
#include "sound.h"

int sound_handle_lip_data(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0 || v->state == 6)
        return -3;
    v->flags |= 0x80;
    return 0;
}
