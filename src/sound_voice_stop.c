/* sound_voice_stop 0x160fc8: stops the voice: its stream channel when stream-backed, else keys its SPU voice off. */
#include "sound.h"

void sound_voice_stop(SoundVoice *v)
{
    if (v == 0)
        return;
    if ((v->bits_84 >> 27) & 1)
        sndcmd_voice_stop(sound_streams[v->stream].channel);
    else
        sndcmd_voice_key_off(v->voice);
}
