/* sndcmd_set_master 0x15c1b0: command 61 (set master volume), two arguments. */
#include "sound.h"

void sndcmd_set_master(int a, int b)
{
    sndcmd_begin(61);
    sndcmd_arg(a);
    sndcmd_arg(b);
    sndcmd_send();
}
