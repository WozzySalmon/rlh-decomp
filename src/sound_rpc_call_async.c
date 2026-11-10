/* sound_rpc_call_async 0x15a610: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts an asynchronous RPC to the sound
 * server (client 0x5212e0): function number, send buffer, mode as given; a
 * 2048-byte receive buffer at 0x521340 and the done callback 0x15a608
 * (verified). Always returns 0. */
#include "sound.h"

int sound_rpc_call_async(int function, void *send, int mode)
{
    sceSifCallRpc(sound_rpc_client, function, mode, send, 2048, sound_rpc_receive, 2048, sound_rpc_done, 0);
    return 0;
}
