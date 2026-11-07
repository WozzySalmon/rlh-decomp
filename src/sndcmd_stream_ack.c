/* sndcmd_stream_ack 0x15ae08: command 9 (channel, value); a real channel also sets the two ack words; marks the ack sent; returns 1. */
#include "sound.h"

int sndcmd_stream_ack(int channel, int value)
{
    if (channel != -1) {
        sndcmd_ack_channel = -1;
        sndcmd_ack_pending = 1;
    }
    sndcmd_begin(9);
    sndcmd_arg(channel);
    sndcmd_arg(value);
    sndcmd_send();
    sndcmd_ack_sent = 1;
    return 1;
}
