/* sndcmd_voice_set_pitch 0x15aca0: Command 3, one voice's pitch; -1 for a voice above 48. The original sign-extends
 * both arguments from 16 bits at the call (sll then sra 16), so they go as short here (verified: the disassembly).
 * Written this way to match: the arguments go as short, giving the original's sll/sra sign extension. */
#include "sound.h"

int sndcmd_voice_set_pitch(int voice, int pitch)
{
    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_begin(3);
    sndcmd_arg(voice);
    sndcmd_arg(pitch);
    sndcmd_send();
    return 0;
}
