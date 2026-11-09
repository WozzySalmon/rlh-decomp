/* sndcmd_stream_channel_buffers 0x15afa0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sound command 13: a stream channel (16-bit), the SPU buffer address and the buffer size (32-bit each; verified: the words). The channel goes through a short as the original's sndcmd_arg takes one. */
#include "sound.h"

void sndcmd_stream_channel_buffers(int channel, unsigned int address, unsigned int size)
{
    sndcmd_begin(13);
    sndcmd_arg((short)channel);
    sndcmd_arg_u32(address);
    sndcmd_arg_u32(size);
    sndcmd_send();
}
