/* sndcmd_stream_request_start 0x15bd88: command 47, asks the stream channel to start; -1 if it is not below the stream limit. */
#include "sound.h"

int sndcmd_stream_request_start(unsigned int channel)
{
    if (!(channel < (unsigned int)sndcmd_stream_limit))
        return -1;
    sndcmd_begin(47);
    sndcmd_arg(channel);
    sndcmd_send();
    return 0;
}
