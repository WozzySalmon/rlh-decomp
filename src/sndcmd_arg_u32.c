/* sndcmd_arg_u32 0x15a800: adds a 32-bit value as two 16-bit arguments, high half first. */
#include "sound.h"

void sndcmd_arg_u32(unsigned int value)
{
    sndcmd_args[sndcmd_arg_count++] = value >> 16;
    sndcmd_args[sndcmd_arg_count++] = value;
}
