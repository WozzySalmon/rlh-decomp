/* sndcmd_cmd43_send 0x15baa8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, reads the stream limit gp-relative (the file's own OWN word) and passes the two 16-bit arguments to sndcmd_arg). Command 43 (channel, a, u32 b); complains if the channel is not below the stream limit. */
#include "sound.h"
#include "system.h"

/* The original reaches the stream limit gp-relative (lw v0,-29860(gp); verified:
 * the words), so it is this file's own small data; the arguments go through
 * sndcmd_arg's 16-bit parameter (sll/sra of each; verified: the words). */
OWN(0x40facc, int sndcmd_stream_limit);

void sndcmd_cmd43_send(int channel, int a, unsigned int b)
{
    if (!(channel < sndcmd_stream_limit)) {
        printf(">>>>>ERROR: SOUND_SetStreamParent_Int\n");
        printf("StrmChan (%d) out of range (0-%d)\n", channel, sndcmd_stream_limit - 1);
        printf("use SOUND_SetMaxStreamLimit to allow more streams\n");
        return;
    }
    sndcmd_begin(43);
    sndcmd_arg((short)channel);
    sndcmd_arg((short)a);
    sndcmd_arg_u32(b);
    sndcmd_send();
}
