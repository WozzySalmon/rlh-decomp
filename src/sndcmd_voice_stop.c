/* sndcmd_voice_stop 0x15ad08: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the outer
 * test is written channel >= 64 with the stream path first, the inner one c > 0 with return -1 in an else arm
 * (which lays that return out as the original's own block), and sndcmd_arg takes (short) channel).
 * Command 5; below 64 it is a channel, from 64 a stream whose channel is looked up (-1 if none); marks it stopped.
 */
#include "sound.h"

int sndcmd_voice_stop(int channel)
{
    if (channel < 0)
        return -1;
    if (channel >= 64) {
        int stream = channel - 64;
        int c = sound_voice_get_channel(stream);

        if (c > 0) {
            sndcmd_voice_stream[stream] = 0xff;
            sndcmd_channel_state[c] = 3;
            channel = c;
        } else
            return -1;
    } else {
        sndcmd_channel_state[channel] = 3;
    }
    sndcmd_begin(5);
    sndcmd_arg(channel);
    sndcmd_send();
    return 0;
}
