/* sound_voice_restore_pitch 0x161070: sends the stored pitch to the voice (and the second voice, if stereo) after a mute. */
#include "sound.h"

void sound_voice_restore_pitch(SoundVoice *v)
{
    if (v == 0)
        return;
    sndcmd_voice_set_pitch(v->voice, v->pitch);
    if ((v->bits_88 >> 1) & 1)
        sndcmd_voice_set_pitch(v->voice2, v->pitch);
}
