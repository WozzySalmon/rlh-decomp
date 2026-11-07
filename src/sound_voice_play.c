/* sound_voice_play 0x160ee8: starts the voice; a stream-backed one (bits_84 bit 27) keys on its stream channel and, if stereo, the second; otherwise sends the SPU play command. */
#include "sound.h"

void sound_voice_play(SoundVoice *v)
{
    if (v == 0)
        return;
    if ((v->bits_84 >> 27) & 1) {
        sndcmd_stream_key_on(sound_streams[v->stream].channel);
        if ((v->bits_88 >> 1) & 1)
            sndcmd_stream_key_on(sound_streams[v->stream].channel2);
    } else {
        sndcmd_voice_play((short)v->bits_84, v->voice, v->param_10, v->param_12, v->pitch,
                          ((v->bits_84 >> 28) & 3) == 2 ? 15 : 5, 8);
    }
}
