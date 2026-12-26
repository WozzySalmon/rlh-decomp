/* sndcmd_spu_reset 0x15aeb8: Sound command 7: re-runs the SPU setup (the port's note; verified: the words send command
 * 7 with no arguments). */
#include "sound.h"

void sndcmd_spu_reset(void)
{
    sndcmd_begin(7);
    sndcmd_send();
}
