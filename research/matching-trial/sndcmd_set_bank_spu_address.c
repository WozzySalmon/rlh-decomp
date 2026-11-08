/* sndcmd_set_bank_spu_address 0x15b000: matching trial (MATCH in place, 13 of 13 instructions; check.sh says LENGTH DIFFERS only because the target has a trailing alignment nop, 2026-11-08). Remembers the SPU address in this file's
 * own word and sends sound command 14 carrying it. */
#include "sound.h"

static unsigned int sndcmd_bank_spu_address;   /* gp-relative: 0x40fa88 */

void sndcmd_set_bank_spu_address(unsigned int address)
{
    sndcmd_bank_spu_address = address;
    sndcmd_begin(14);
    sndcmd_arg_u32(address);
    sndcmd_send();
}
