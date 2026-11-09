/* sound_rpc_init 0x15a4e0: UNCHECKED (match_check.py: NO MATCH, 28 word(s) differ, ours 73 words, original 73; the same instructions with other saved registers and the address set-up of the second loop placed differently: the original keeps the high half of the client address in s2, the client pointer in s0 and the message's high half in s1 after the first loop, ours the client pointer in s1 and puts the message's high half in s0).
 * Starts the IOP side of the sound driver (verified: the words). Clears a word at 0x521240, then for each of the 48 voices and
 * stream channels zeroes the channel state, channel flags, the unnamed per-channel byte table, the voice state and sets
 * the voice's stream to 0xff; initialises the SIF RPC client and binds it to the IOP's sound server (RPC id 0x12345).
 * A failed bind prints "error: sceSifBindRpc" and spins forever; a good one waits about 10000 passes of a few nops and
 * binds again until the client has a server (client + 0x24 set); returns 1. The spins are `nop`s the compiler pads
 * with 4 and 3 more, so one asm nop each. The export's range runs on 3 words past the function, then sound_rpc_done (0x15a608,
 * a `j` to sound_iop_report_handler) which is a separate two-word routine. */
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
    } while (*(int *)(sound_rpc_client + 0x24) == 0);
    return 1;
}
