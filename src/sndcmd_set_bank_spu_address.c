/* sndcmd_set_bank_spu_address 0x15b000: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; from the
 * matching trial).
 * Remembers the SPU address in this file's
 * own word and sends sound command 14 carrying it. */
#include "sound.h"

OWN(0x40fa88, unsigned int sndcmd_bank_spu_address);   /* the bank's SPU address (verified: gp-relative in the original) */

void sndcmd_set_bank_spu_address(unsigned int address)
{
    sndcmd_bank_spu_address = address;
    sndcmd_begin(14);
    sndcmd_arg_u32(address);
    sndcmd_send();
}
