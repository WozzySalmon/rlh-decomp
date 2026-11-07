/* sndcmd_voice_stop 0x15ad08: command 5; below 64 it is a channel, from 64 a stream whose channel is looked up (-1 if none); marks it stopped. */
#include "sound.h"

int sndcmd_voice_stop(int channel)
{
    if (channel < 0)
        return -1;
    if (channel < 64) {
        sndcmd_channel_state[channel] = 3;
    } else {
        int stream = channel - 64;
        int c = sound_voice_get_channel(stream);

        if (c <= 0)
            return -1;
        sndcmd_voice_stream[stream] = 0xff;
        sndcmd_channel_state[c] = 3;
        channel = c;
    }
    sndcmd_begin(5);
    sndcmd_arg(channel);
    sndcmd_send();
    return 0;
}
