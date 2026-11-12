/* sndcmd_set_file_window 0x15b9d8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the file number goes as short, giving the original's sll/sra sign extension).
 * Command 41 (file, offset, length): the byte range of the file the next load or stream uses.
 * The original sign-extends the file number from 16 bits at the call (sll then sra 16), so it goes as short
 * (verified: the disassembly). */
#include "sound.h"

void sndcmd_set_file_window(int file, unsigned int offset, unsigned int length)
{
    sndcmd_begin(0x29);
    sndcmd_arg((short)file);
    sndcmd_arg_u32(offset);
    sndcmd_arg_u32(length);
    sndcmd_send();
}
