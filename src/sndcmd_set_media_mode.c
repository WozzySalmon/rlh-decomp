/* sndcmd_set_media_mode 0x15ba38: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sends sound command 42 (disc media mode) with one 16-bit argument (verified: disassembly). */
#include "sound.h"

void sndcmd_set_media_mode(int mode)
{
    sndcmd_begin(42);
    sndcmd_arg((short)mode);
    sndcmd_send();
}
