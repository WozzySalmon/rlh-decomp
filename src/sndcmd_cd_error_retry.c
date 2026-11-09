/* sndcmd_cd_error_retry 0x15bfe8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 53 (after a CD error, makes the IOP request the stream again), no arguments (verified: disassembly). */
#include "sound.h"

void sndcmd_cd_error_retry(void)
{
    sndcmd_begin(53);
    sndcmd_send();
}
