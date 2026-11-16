/* sound_rpc_flush_commands 0x15b698: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * sndcmd_ack_sent and sndcmd_pos are the file's own gp-relative data (OWN)).
 * If the last RPC finished, sends an ack if none went out, starts the RPC with the command buffer, empties it and
 * returns the old buffer position; -1 while busy. */
#include "sound.h"

OWN(0x40fad0, signed char sndcmd_ack_sent);
OWN(0x40fa78, int sndcmd_pos);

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
