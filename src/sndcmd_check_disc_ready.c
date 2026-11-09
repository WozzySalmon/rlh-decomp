/* sndcmd_check_disc_ready 0x15c008: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 55 (the IOP checks whether the CD drive is ready), no arguments (verified: disassembly). */
#include "sound.h"

int sndcmd_check_disc_ready(void)
{
    sndcmd_begin(55);
    sndcmd_send();
}
