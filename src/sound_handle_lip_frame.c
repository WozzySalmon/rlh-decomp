/* sound_handle_lip_frame 0x160678: marks the handle's voice as wanting a lip frame (flag 0x100), only while it is
 * in state 6. */
#include "sound.h"

int sound_handle_lip_frame(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0 || v->state != 6)
        return -3;
    v->flags |= 0x100;
    return 0;
}
