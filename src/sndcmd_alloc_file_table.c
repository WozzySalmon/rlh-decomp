/* sndcmd_alloc_file_table 0x15b918: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 35 (allocates the IOP file table) with one 16-bit argument (verified: disassembly). */
#include "sound.h"

void sndcmd_alloc_file_table(unsigned int count)
{
    sndcmd_begin(35);
    sndcmd_arg((short)count);
    sndcmd_send();
}
