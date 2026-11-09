/* sndcmd_free_sound_table 0x15b9a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 38 (frees the IOP sound table), no arguments (verified: disassembly). */
#include "sound.h"

void sndcmd_free_sound_table(void)
{
    sndcmd_begin(38);
    sndcmd_send();
}
