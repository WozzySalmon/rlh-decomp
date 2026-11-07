/* sndcmd_stream_set_volumes 0x15c128: command 58 (channel, left, right, third): the stream channel's volumes. */
#include "sound.h"

void sndcmd_stream_set_volumes(int channel, int left, int right, int third)
{
    sndcmd_begin(58);
    sndcmd_arg(channel);
    sndcmd_arg(left);
    sndcmd_arg(right);
    sndcmd_arg(third);
    sndcmd_send();
}
