/* sndcmd_register_sound_spu_address 0x15b7a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sound command 28: a sound id (16-bit) and its SPU address (32-bit) (verified: the words). */
#include "sound.h"

void sndcmd_register_sound_spu_address(int sound, unsigned int address)
{
    sndcmd_begin(28);
    sndcmd_arg((short)sound);
    sndcmd_arg_u32(address);
    sndcmd_send();
}
