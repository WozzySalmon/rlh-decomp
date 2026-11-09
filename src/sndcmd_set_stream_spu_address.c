/* sndcmd_set_stream_spu_address 0x15bfa0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Keeps the SPU address in this file's word and sends sound command 49 carrying it (verified: disassembly).
 * The second parameter is not used (the header says sectors; inferred from the call site only). */
#include "sound.h"

OWN(0x40fa90, unsigned int sndcmd_stream_spu_address);   /* where CD stream loads land in SPU RAM (verified: gp-relative here) */

void sndcmd_set_stream_spu_address(unsigned int spu_address, int sectors)
{
    sndcmd_stream_spu_address = spu_address;
    sndcmd_begin(49);
    sndcmd_arg_u32(spu_address);
    sndcmd_send();
}
