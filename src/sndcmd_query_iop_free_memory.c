/* sndcmd_query_iop_free_memory 0x15bd08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 45 (asks the IOP for its largest free block), no arguments (verified: disassembly). */
#include "sound.h"

void sndcmd_query_iop_free_memory(void)
{
    sndcmd_begin(45);
    sndcmd_send();
}
