/* sndcmd_arg 0x15a7d8: Adds a 16-bit argument to the open sound command. */
#include "sound.h"
OWN(0x40fadc, int sndcmd_arg_count);   /* reached gp-relative in the original (own_fix.py) */

void sndcmd_arg(short value)
{
    sndcmd_args[sndcmd_arg_count++] = value;
}
