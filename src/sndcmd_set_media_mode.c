/* sndcmd_set_media_mode 0x15ba38: Sends sound command 42 (disc media mode) with one 16-bit argument (verified:
 * disassembly). */
#include "sound.h"

void sndcmd_set_media_mode(int mode)
{
    sndcmd_begin(42);
    sndcmd_arg(mode);
    sndcmd_send();
}
