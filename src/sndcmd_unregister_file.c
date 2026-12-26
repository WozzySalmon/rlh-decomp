/* sndcmd_unregister_file 0x15b8d8: Sends sound command 32 (drops a file from the IOP file table) with one 16-bit
 * argument (verified: disassembly). */
#include "sound.h"

void sndcmd_unregister_file(int file)
{
    sndcmd_begin(32);
    sndcmd_arg(file);
    sndcmd_send();
}
