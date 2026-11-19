/* sound_rpc_init 0x15a4e0: byte for byte the original's (match_check.py: MATCH, 2026-11-09, since sound_rpc_client
 * is int[]: the wait loop reads the client's server word at +36, where char[] read byte 9; pass 2, batch 042).
 * Starts the IOP side of the sound driver (verified: the words). Clears a word at 0x521240, then for each of the 48 voices and
 * stream channels zeroes the channel state, channel flags, the unnamed per-channel byte table, the voice state and sets
 * the voice's stream to 0xff; initialises the SIF RPC client and binds it to the IOP's sound server (RPC id 0x12345).
 * A failed bind prints "error: sceSifBindRpc" and spins forever; a good one waits about 10000 passes of a few nops and
 * binds again until the client has a server (the word 9 of the client, +0x24, set); returns 1. The spins are `nop`s the
 * compiler pads with 4 and 3 more, so one asm nop each. The export's range also holds sound_rpc_done (0x15a608),
 * written below. */
#include "sound.h"
#include "system.h"

int sound_rpc_init(void)
{
    int i;

    sound_rpc_pending = 0;
    for (i = 0; i < 48; i++) {
        sndcmd_channel_state[i] = 0;
        sndcmd_channel_flags[i] = 0;
        sndcmd_channel_b0[i] = 0;
        sndcmd_voice_state[i] = 0;
        sndcmd_voice_stream[i] = 255;
    }
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(sound_rpc_client, 0x12345, 0) < 0) {
            printf("error: sceSifBindRpc \n");
            for (;;)
                __asm__ volatile("nop");
        }
        i = 10000;
        do {
            i--;
            __asm__ volatile("nop");
        } while (i != -1);
    } while (sound_rpc_client[9] == 0);
    return 1;
}

/* sound_rpc_done 0x15a608 (no export entry: the export folds it into sound_rpc_init's range, so it is written here,
 * right after it, and compared as part of it). The sound RPC's completion callback (sound_rpc_call_async passes it):
 * reads the IOP's report through sound_iop_report_handler, a jump to it (verified from the words). */
void sound_rpc_done(void *arg)
{
    sound_iop_report_handler();
}
