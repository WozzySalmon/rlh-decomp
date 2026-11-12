/* sndcmd_fx_off 0x15b760: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since sndcmd_arg takes the argument as a 16-bit short, which the original sign-extends here).
 * Command 0x19 (effects off) with one argument, used as the
 * command's 16-bit value: the original sign-extends it in this function (sll/sra). */
#include "sound.h"

void sndcmd_fx_off(int a)
{
    sndcmd_begin(0x19);
    sndcmd_arg((short)a);
    sndcmd_send();
}
