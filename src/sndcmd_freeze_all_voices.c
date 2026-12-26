/* sndcmd_freeze_all_voices 0x15ae78: Command 10, saves every voice's pitch and zeroes them. */
#include "sound.h"

void sndcmd_freeze_all_voices(void)
{
    sndcmd_begin(10);
    sndcmd_send();
}
