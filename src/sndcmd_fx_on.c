/* sndcmd_fx_on 0x15b728: command 0x18 (effects on) with one argument. */
#include "sound.h"

void sndcmd_fx_on(int voice)
{
    sndcmd_begin(0x18);
    sndcmd_arg(voice);
    sndcmd_send();
}
