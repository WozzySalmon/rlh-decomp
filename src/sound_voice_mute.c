/* sound_voice_mute 0x161010: sets the voice's pitch (and the second voice's, if stereo) to 0. */
#include "sound.h"

void sound_voice_mute(SoundVoice *v)
{
    if (v == 0)
        return;
    sndcmd_voice_set_pitch(v->voice, 0);
    if ((v->bits_88 >> 1) & 1)
        sndcmd_voice_set_pitch(v->voice2, 0);
}
