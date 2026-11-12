/* sndcmd_stream_key_on 0x15bd30: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the stream limit is this file's own gp-relative word (OWN) and sndcmd_arg takes the channel sign-extended to 16 bits). Command 46, keys on a stream channel; -1 if it is not below the stream limit. */
#include "sound.h"

OWN(0x40facc, int sndcmd_stream_limit);

int sndcmd_stream_key_on(int channel)
{
    if (!((unsigned int)channel < (unsigned int)sndcmd_stream_limit))
        return -1;
    sndcmd_begin(46);
    sndcmd_arg((short)channel);
    sndcmd_send();
    return 0;
}
