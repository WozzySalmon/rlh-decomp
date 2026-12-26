/* sndcmd_stream_set_volumes 0x15c128: Command 58 (channel, left, right, third): the stream channel's volumes, each
 * sent as a 16-bit value (verified: sndcmd_arg stores a halfword).
 * Written this way to match: the three volumes go through 16-bit locals (converted where the original converts them)
 * while channel keeps its (short) cast at the call. */
#include "sound.h"

void sndcmd_stream_set_volumes(int channel, int left, int right, int third)
{
    short l = left;
    short r = right;
    short t = third;

    sndcmd_begin(58);
    sndcmd_arg(channel);
    sndcmd_arg(l);
    sndcmd_arg(r);
    sndcmd_arg(t);
    sndcmd_send();
}
