/* sndcmd_alloc_sound_table 0x15b970: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 37 (allocates the IOP sound table) with one 16-bit argument (verified: disassembly). */
#include "sound.h"

void sndcmd_alloc_sound_table(unsigned int count)
{
    sndcmd_begin(37);
    sndcmd_arg((short)count);
    sndcmd_send();
}
