/* sndcmd_voice_play 0x15ab40: Marks the SPU voice used and sends the play command (0); -1 for a voice above 48.
 * Written this way to match: the play volume d + e*256 computed in a local before sndcmd_begin, which keeps one saved
 * register fewer. */
#include "sound.h"

int sndcmd_voice_play(int a, int voice, int b, int c, int pitch, int d, int e)
{
    int vol;

    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_voice_state[voice] = 3;
    vol = d + e * 256;
    sndcmd_begin(0);
    sndcmd_arg(a);
    sndcmd_arg(voice);
    sndcmd_arg(b);
    sndcmd_arg(c);
    sndcmd_arg(pitch);
    sndcmd_arg(vol);
    sndcmd_send();
    return 0;
}
