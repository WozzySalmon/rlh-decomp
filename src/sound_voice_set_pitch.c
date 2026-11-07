/* sound_voice_set_pitch 0x160ec8: sends the voice its stored pitch (nothing for a null voice). */
#include "sound.h"

void sound_voice_set_pitch(SoundVoice *v)
{
    if (v)
        sndcmd_voice_set_pitch(v->voice, v->pitch);
}
