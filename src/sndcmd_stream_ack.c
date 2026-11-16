/* sndcmd_stream_ack 0x15ae08: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the file's
 * own three globals are OWN (gp-relative) and the ack store and the return value share one $2-pinned constant (a
 * nudge)).
 * Command 9 (channel, value); a real channel also sets the two ack words; marks the ack sent; returns 1. */
#include "sound.h"

OWN(0x40fa84, int sndcmd_ack_pending);
OWN(0x40fa9c, int sndcmd_ack_channel);
OWN(0x40fad0, signed char sndcmd_ack_sent);

int sndcmd_stream_ack(int channel, int value)
{
    register int one asm("$2"); /* nudge: one constant for the ack store and the return value, in v0 as the original has it; set after the last call, so no call lies between its set and its use */
    if (channel != -1) {
        sndcmd_ack_channel = -1;
        sndcmd_ack_pending = 1;
    }
    sndcmd_begin(9);
    sndcmd_arg(channel);
    sndcmd_arg(value);
    sndcmd_send();
    one = 1;
    sndcmd_ack_sent = one;
    return one;
}
