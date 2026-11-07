/* voice_fx_off 0x160c08: turns the effects off on the handle's SPU voice, and its second voice when stereo. */
#include "sound.h"

int voice_fx_off(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    v = sound_voice_of_handle(handle);
    if (v == 0)
        return -3;
    sound_fx_off(v->voice);
    if ((v->bits_88 >> 1) & 1)
        sound_fx_off(v->voice2);
    return 0;
}
