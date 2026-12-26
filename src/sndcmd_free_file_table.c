/* sndcmd_free_file_table 0x15b950: Sends sound command 36 (frees the IOP file table), no arguments (verified:
 * disassembly). */
#include "sound.h"

void sndcmd_free_file_table(void)
{
    sndcmd_begin(36);
    sndcmd_send();
}
