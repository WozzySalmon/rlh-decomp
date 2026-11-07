/* sound_rpc_flush_commands 0x15b698: if the last RPC finished, sends an ack if none went out, starts the RPC with the command buffer, empties it and returns the old buffer position; -1 while busy. */
#include "sound.h"

int sound_rpc_flush_commands(int mode)
{
    int old;

    if (sceSifCheckStatRpc(sound_rpc_client) != 0)
        return -1;
    if (sndcmd_ack_sent == 0)
        sndcmd_stream_ack(-1, 0);
    sndcmd_ack_sent = 0;
    sound_rpc_call_async(0, sndcmd_buffer, mode);
    old = sndcmd_pos;
    sndcmd_buffer[0] = 0;
    sndcmd_pos = 0;
    return old;
}
