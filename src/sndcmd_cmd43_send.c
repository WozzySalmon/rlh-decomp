/* sndcmd_cmd43_send 0x15baa8: command 43 (channel, a, u32 b); complains if the channel is not below the stream limit. */
#include "sound.h"
#include "system.h"

void sndcmd_cmd43_send(int channel, int a, unsigned int b)
{
    if (!(channel < sndcmd_stream_limit)) {
        printf(">>>>>ERROR: SOUND_SetStreamParent_Int\n");
        printf("StrmChan (%d) out of range (0-%d)\n", channel, sndcmd_stream_limit - 1);
        printf("use SOUND_SetMaxStreamLimit to allow more streams\n");
        return;
    }
    sndcmd_begin(43);
    sndcmd_arg(channel);
    sndcmd_arg(a);
    sndcmd_arg_u32(b);
    sndcmd_send();
}
