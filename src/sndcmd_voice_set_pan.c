/* sndcmd_voice_set_pan 0x15ac20: command 2, one voice's left and right volumes; -1 for a voice above 48. */
#include "sound.h"

int sndcmd_voice_set_pan(int voice, int left, int right)
{
    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_begin(2);
    sndcmd_arg(voice);
    sndcmd_arg(left);
    sndcmd_arg(right);
    sndcmd_send();
    return 0;
}
