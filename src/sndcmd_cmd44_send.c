/* sndcmd_cmd44_send 0x15bb58: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Command 44 (stream channel << 8 | parent, SPU channel, three values, a u32); complains about a channel, parent
 * or SPU channel out of range. */
#include "sound.h"
#include "system.h"
OWN(0x40facc, int sndcmd_stream_limit);   /* reached gp-relative in the original (own_fix.py) */

void sndcmd_cmd44_send(unsigned int channel, unsigned int parent, unsigned int spu, int a, int b, int c, unsigned int d)
{
    if (!(channel < (unsigned int)sndcmd_stream_limit)) {
        printf(">>>>>ERROR: SOUND_SetStreamChild_Int\n");
        printf("StrmChan (%d) out of range (0-%d)\n", channel, sndcmd_stream_limit - 1);
        printf("use SOUND_SetMaxStreamLimit to allow more streams\n");
        return;
    }
    if (!(parent < 49)) {
        printf(">>>>>ERROR: SOUND_SetStreamChild_Int\n");
        printf("Parent (%d) out of range (0-MAX_SPU_CHANNELS)\n", parent);
        return;
    }
    if (!(spu < 49)) {
        printf(">>>>>ERROR: SOUND_SetStreamChild_Int\n");
        printf("SPUChan (%d) out of range (0-MAX_SPU_CHANNELS)\n", spu);
        return;
    }
    sndcmd_begin(44);
    sndcmd_arg((channel << 8) | parent);
    sndcmd_arg(spu);
    sndcmd_arg(a);
    sndcmd_arg(b);
    sndcmd_arg(c);
    sndcmd_arg_u32(d);
    sndcmd_send();
}
