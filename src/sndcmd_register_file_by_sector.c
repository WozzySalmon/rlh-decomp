/* sndcmd_register_file_by_sector 0x15b7f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sound command 30: file id (16-bit), start sector (32), size (32), source type (16), data offset (32) (verified: the words; the header's parameter names are inferred). */
#include "sound.h"

void sndcmd_register_file_by_sector(int file, unsigned int sector, unsigned int bytes, int a3, int a4)
{
    sndcmd_begin(30);
    sndcmd_arg((short)file);
    sndcmd_arg_u32(sector);
    sndcmd_arg_u32(bytes);
    sndcmd_arg((short)a3);
    sndcmd_arg_u32(a4);
    sndcmd_send();
}
