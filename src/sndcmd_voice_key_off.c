/* sndcmd_voice_key_off 0x15adb8: command 4, keys an SPU voice off; -1 for a voice above 48. */
#include "sound.h"

int sndcmd_voice_key_off(int voice)
{
    if ((unsigned int)voice > 48)
        return -1;
    sndcmd_begin(4);
    sndcmd_arg(voice);
    sndcmd_send();
    return 0;
}
