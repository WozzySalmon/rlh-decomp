/* sndcmd_fx_on 0x15b728: Command 0x18 (effects on) with one argument.
 * Written this way to match: the argument goes through (short) as sndcmd_arg's other callers do, giving the original's
 * sll 0x10 / sra 0x10 before the call. */
#include "sound.h"

void sndcmd_fx_on(int voice)
{
    sndcmd_begin(0x18);
    sndcmd_arg(voice);
    sndcmd_send();
}
