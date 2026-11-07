/* sndcmd_arg 0x15a7d8: adds a 16-bit argument to the open sound command. */
#include "sound.h"

void sndcmd_arg(int value)
{
    sndcmd_args[sndcmd_arg_count++] = value;
}
