/* sndcmd_stream_ack 0x15ae08: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since it is a void
 * function).
 * Command 9 (channel, value); a real channel also sets the two ack words; marks the ack sent. It returns nothing:
 * the 1 left in v0 is the register of the ack-sent store (verified: as void it matches, and no caller reads v0 after it). */
#include "sound.h"

OWN(0x40fa84, int sndcmd_ack_pending);
OWN(0x40fa9c, int sndcmd_ack_channel);
OWN(0x40fad0, signed char sndcmd_ack_sent);

void sndcmd_stream_ack(int channel, int value)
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
}
