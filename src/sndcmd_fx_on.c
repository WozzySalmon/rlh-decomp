/* sndcmd_fx_on 0x15b728: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the argument goes through (short) as sndcmd_arg's other callers do, giving the original's sll 0x10 / sra 0x10 before the call). Command 0x18 (effects on) with one argument. */
#include "sound.h"

void sndcmd_fx_on(int voice)
{
    sndcmd_begin(0x18);
    sndcmd_arg((short)voice);
    sndcmd_send();
}
