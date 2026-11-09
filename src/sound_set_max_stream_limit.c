/* sound_set_max_stream_limit 0x15af48: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the number of stream channels (at most 48) and sends sound command 16 with it; returns -1 when the limit is
 * over 48, else 0 (verified: the words). The count is this file's own gp-relative word (OWN, read gp-relative in find_free too). */
#include "sound.h"

OWN(0x40facc, int sndcmd_stream_limit);

int sound_set_max_stream_limit(unsigned int limit)
{
    if (limit > 48)
        return -1;
    sndcmd_stream_limit = limit;
    sndcmd_begin(16);
    sndcmd_arg((short)limit);
    sndcmd_send();
    return 0;
}
