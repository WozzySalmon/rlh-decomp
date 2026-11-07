/* sndcmd_fx_off 0x15b760: command 0x19 (effects off) with one argument. */
#include "sound.h"

void sndcmd_fx_off(int a)
{
    sndcmd_begin(0x19);
    sndcmd_arg(a);
    sndcmd_send();
}
