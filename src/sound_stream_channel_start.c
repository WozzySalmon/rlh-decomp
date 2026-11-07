/* sound_stream_channel_start 0x15a8b0: claims a stream channel (128 = any free one) and a voice, marks them, and sends the start command (1); returns the channel or -1. */
#include "sound.h"
#include "system.h"

int sound_stream_channel_start(int a0, int channel, int voice, int voice2, int a4, int a5, int a6, int a7,
                               unsigned int mode, int a9, int a10, unsigned int a11)
{
    if (channel == 128)
        channel = sound_stream_channel_find_free();
    if (channel < 0) {
        printf("SOUND_PlayStream\n");
        printf("No free stream channels\n");
        return -1;
    }
    if (channel >= sndcmd_stream_limit) {
        printf(">>>>>ERRROR: SOUND_PlayStream\n");
        printf("Stream (%d) out of range\n", channel);
        printf("Call SOUND_SetMaxStreamLimit to allow more\n");
        return -1;
    }
    sndcmd_channel_flags[channel] = 0;
    sndcmd_channel_state[channel] = 2;
    if ((unsigned int)voice > 48)
        return -1;
    if (mode < 2) {
        sndcmd_voice_stream[voice] = channel;
        sndcmd_voice_state[voice] = 3;
        if (voice2 != -1)
            sndcmd_voice_state[voice2] = 3;
    } else {
        sndcmd_voice_stream[voice] = channel;
    }
    sndcmd_begin(1);
    sndcmd_arg(a0);
    sndcmd_arg(voice + (channel << 8));
    sndcmd_arg(a4);
    sndcmd_arg(a5);
    sndcmd_arg(a7);
    sndcmd_arg(mode);
    sndcmd_arg(a9 + (a10 << 8));
    sndcmd_arg(voice2);
    sndcmd_arg(a6);
    sndcmd_arg_u32(a11);
    sndcmd_send();
    return channel;
}
