/* sndcmd_voice_set_pitch 0x15aca0: command 3, one voice's pitch; -1 for a voice above 48. */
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
