/* sndcmd_stream_key_on 0x15bd30: command 46, keys on a stream channel; -1 if it is not below the stream limit. */
#include "sound.h"

int sndcmd_stream_key_on(int channel)
{
    if (!((unsigned int)channel < (unsigned int)sndcmd_stream_limit))
        return -1;
    sndcmd_begin(46);
    sndcmd_arg(channel);
    sndcmd_send();
    return 0;
}
