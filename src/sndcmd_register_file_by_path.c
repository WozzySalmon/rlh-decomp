/* sndcmd_register_file_by_path 0x15b878: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sound command 31: file id (16-bit), data offset (32-bit) and the path string (verified: the words). */
#include "sound.h"

void sndcmd_register_file_by_path(int file, const char *path, int a2)
{
    sndcmd_begin(31);
    sndcmd_arg((short)file);
    sndcmd_arg_u32(a2);
    sndcmd_arg_string(path);
    sndcmd_send();
}
