/* sndcmd_stream_request_start 0x15bd88: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * stream limit is this file's own gp-relative word (OWN) and sndcmd_arg takes the channel sign-extended to 16
 * bits).
 * Command 47, asks the stream channel to start; -1 if it is not below the stream limit. */
#include "sound.h"

OWN(0x40facc, int sndcmd_stream_limit);

int sndcmd_stream_request_start(unsigned int channel)
{
    if (!(channel < (unsigned int)sndcmd_stream_limit))
        return -1;
    sndcmd_begin(47);
    sndcmd_arg(channel);
    sndcmd_send();
    return 0;
}
