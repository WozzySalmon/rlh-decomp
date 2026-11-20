/* sndcmd_stream_ack 0x15ae08: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 29 words, original 28; the
 * 1 is built twice (for the byte store in v1 and the result in v0) where the original builds it once in v0, one
 * word more in ours; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the file's own three globals are OWN (gp-relative) and the ack store and the return
 * value share one $2-pinned constant (a nudge).
 * Command 9 (channel, value); a real channel also sets the two ack words; marks the ack sent; returns 1. */
#include "sound.h"

OWN(0x40fa84, int sndcmd_ack_pending);
OWN(0x40fa9c, int sndcmd_ack_channel);
OWN(0x40fad0, signed char sndcmd_ack_sent);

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
